import {readFileSync} from 'node:fs';
import {resolve,dirname} from 'node:path';
import {kernel,data} from './compute.mjs';

// Quoted headers are include-once. Load device modules in first-use order.
export function link(file,compile,readSource=p=>readFileSync(p,'utf8')) {
  const modules=new Map();
  function unit(path) {
    const seen=new Set(),stack=new Set();
    function read(p) {
      if(stack.has(p)) throw Error('include cycle: '+p);
      if(seen.has(p)) return '';
      seen.add(p);stack.add(p);
      const text=readSource(p).replace(/\r/g,'')
        .replace(/\/\*[\s\S]*?\*\/|\/\/[^\n]*/g,s=>s.replace(/[^\n]/g,' '))
        .replace(/^[ \t]*#include\s+"([^"\n]+)"[ \t]*$/gm,(_,name)=>read(resolve(dirname(p),name)))
        .replace(/^[ \t]*#pragma db32 (gpu|spu|data) "([^"\n]+)"[ \t]*$/gm,(_,type,name)=>{
          const target=resolve(dirname(p),name);
          if(modules.has(target)&&modules.get(target)!==type) throw Error('conflicting module '+name);
          modules.set(target,type);
          return '';
        });
      stack.delete(p);
      return text;
    }
    return inline(read(path));
  }
  const cpu=unit(resolve(file));
  let asm=compile(cpu);
  for(const [p,type] of modules) {
    try {
      const body=unit(p);
      asm+='\n'+(type==='data'?data(body):kernel(body));
    } catch(e) {throw Error(p+': '+e.message);}
  }
  if(modules.size) {
    const labels=new Set();
    for(const [,name] of asm.matchAll(/^(\w+):/gm)) {
      if(labels.has(name)) throw Error('duplicate label '+name);
      labels.add(name);
    }
    for(const [,names] of cpu.matchAll(/extern\s+int\s+([^;]+);/g))
      for(const name of names.split(',')) if(!labels.has(name.trim())) throw Error('missing export '+name.trim());
  }
  return asm;
}

// Inline void helpers before assigning registers. Only simple read-only arguments.
export function inline(src) {
  // Integer constants for shared device addresses and bit masks.
  const constants=new Map();
  src=src.replace(/^[ \t]*#define\s+(\w+)\s+(0x[\da-fA-F]+|\d+)[ \t]*$/gm,(_,key,val)=>{
    if(constants.has(key))throw Error('duplicate constant '+key);
    constants.set(key,val);return '';
  });
  if(constants.size)src=src.replace(/\b\w+\b/g,key=>constants.get(key)??key);
  const defs=new Map();
  const ranges=[];
  src.replace(/static\s+inline\s+void\s+(\w+)\s*\(([^)]*)\)\s*\{/g,(m,n,args,off,text)=>{
    if(defs.has(n)) throw Error('duplicate function '+n);
    const refs=new Set();
    const params=args.trim()==='void'||!args.trim()?[]:args.split(',').map(s=>{
      const t=s.trim().match(/^(int|float|Lane)\s+(\w+)$/);
      if(!t) throw Error('invalid parameter '+s);
      if(t[1]==='Lane') refs.add(t[2]);
      return t[2];
    });
    if(new Set(params).size!==params.length) throw Error("duplicate parameter "+n);
    let depth=1,i=off+m.length;
    for(;i<text.length&&depth;i++) {
      if(text[i]==='{') depth++;
      if(text[i]==='}') depth--;
    }
    if(depth) throw Error('unterminated '+n);
    const body=text.slice(off+m.length,i-1);
    if(/\breturn\b/.test(body)) throw Error('inline return unsupported');
    for(const arg of params)
      if(!refs.has(arg)&&new RegExp('\\b'+arg+'\\s*=(?!=)').test(body)) throw Error('read-only argument '+arg);
    defs.set(n,{params,body,refs});
    ranges.push([off,i]);
    return m;
  });
  for(const [a,b] of ranges.reverse()) src=src.slice(0,a)+src.slice(b);
  let counter=0;
  function expand(s,stack=[]) {
    return s.replace(/\b(\w+)\s*\(([^();]*)\)\s*;/g,(whole,name,args)=>{
      if(!defs.has(name)) return whole;
      if(stack.includes(name)) throw Error('recursive inline '+name);
      const {params,body,refs}=defs.get(name);
      const values=args.trim()?args.split(',').map(x=>x.trim()):[];
      if(values.length!==params.length||values.some(x=>!/^(0x[\da-fA-F]+|-?\d+(\.\d+)?|[a-zA-Z_]\w*(\.[ifu])?)$/.test(x)))
        throw Error('bad arguments to '+name);
      for(const [i,param] of params.entries()) if(refs.has(param)&&!/^[a-zA-Z_]\w*$/.test(values[i])) throw Error('expected Lane for '+param);
      const env=new Map(params.map((p,i)=>[p,values[i]]));
      const prefix='inl'+(++counter)+'_';
      for(const [,n] of body.matchAll(/^\s*(\w+):/gm)) env.set(n,prefix+n);
      return '{\n'+expand(body.replace(/(?<!\.)\b\w+\b/g,k=>env.get(k)??k),[...stack,name])+'\n}';
    });
  }
  return expand(src);
}
