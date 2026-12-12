import {floatExpr} from './float-expr.mjs';
// DB32 lane C. Named union slots are allocated in declaration order.
// Floating expressions lower to individually rounded operations.
const builtin=new Map(Object.entries({
  normalize3:['norm3','r'],reflect3:['reflect3','rr'],sub3:['vsub','rr'],
  uniform:['uniform','n'],lane_id:['id','n'],read_word:['ld','rn'],read_byte:['ldb','rn'],
  write_word:['st','rrn'],write_rgb:['rgb','rrn'],scale3:['vscale','rr'],add3:['vadd','rr'],
  dot3:['dot3','rr'],hit_sphere:['sphere','rrr'],sqrtf:['sqrt','r'],rsqrtf:['rsqrt','r'],
  fminf:['fmin','rr'],fmaxf:['fmax','rr']
}));
const operations=new Map(Object.entries({
  '+':'add','-':'sub','*':'mul','/':'div','<':'lt','&':'and','^':'xor','<<':'shl','>>':'shr'
}));
export function kernel(source) {
  const match=source.trim().match(/^void\s+(\w+)\s*\(void\)\s*\{([\s\S]*)\}$/);
  if(!match) throw Error('expected void kernel(void)');
  const [,name,body]=match, out=[name+':'], slots=new Map([['zero','g0']]);
  const reg=x=>{
    const r=slots.get(x.replace(/\.[ifu]$/,''));
    if(!r) throw Error('unknown lane '+x);
    return r;
  };
  const emit=(op,...args)=>out.push(' g.'+op+' '+args.join(','));
  const count=1+[...body.matchAll(/^\s*Lane ([\w, ]+);/gm)].reduce((sum,m)=>sum+m[1].split(',').length,0);
  for(const raw of body.split('\n')) {
    const line=raw.trim();
    if(!line||line==='{'||line==='}') continue;
    let m;
    if((m=line.match(/^Lane ([\w, ]+);$/))) {
      for(const n of m[1].split(',').map(x=>x.trim())) {
        if(slots.has(n)||slots.size>=32||!/^[a-zA-Z_]\w*$/.test(n)) throw Error('invalid lane '+n);
        slots.set(n,'g'+slots.size);
      }
    } else if(/^\w+:$/.test(line)) out.push(line);
    else if((m=line.match(/^if \((!?)(\w+\.[iu])\) goto (\w+);$/))) emit(m[1]?'bz':'bnz',reg(m[2]),m[3]);
    else if((m=line.match(/^goto (\w+);$/))) emit('jmp',m[1]);
    else {
      const parts=line.match(/^(?:(\w+(?:\.[ifu])?) = )?([^;]+);$/);
      if(!parts) throw Error('bad statement '+line);
      const [,lhs,rhs]=parts,d=lhs?reg(lhs):null;
      if(d==='g0') throw Error('zero is read-only');
      if(lhs?.endsWith('.f') && !/^(-?\d+(\.\d+)?|\w+(\.[ifu])?|\(float\) \w+\.i)$/.test(rhs)
         && !/^(dot3|hit_sphere|read_word|uniform|lane_id|read_byte)\(/.test(rhs)) {
        floatExpr(rhs,d,reg,emit,count);
      } else if((m=rhs.match(/^(\w+)\((.*)\)$/))) {
        const [op,sig]=builtin.get(m[1])??[];
        const args=m[2].split(',').map(x=>x.trim());
        if(!op||sig.length!==args.length||Boolean(d)===m[1].startsWith('write_')) throw Error('bad builtin '+line);
        const operands=args.map((x,i)=>{
          if(sig[i]==='r') return reg(x);
          if(!/^\d+$/.test(x)) throw Error('expected index '+x);
          return x;
        });
        emit(op,...(d?[d]:[]),...operands);
      } else if(!d) throw Error('missing destination '+line);
      else if(/^-?(?:0x[\da-fA-F]+|\d+(?:\.\d+)?)$/.test(rhs)||/^\w+-\w+$/.test(rhs))
        emit(lhs.endsWith('.f')?'fli':'li',d,rhs);
      else if((m=rhs.match(/^\((float|int)\) (\w+\.[if])$/))) emit(m[1]==='float'?'itof':'ftoi',d,reg(m[2]));
      else if((m=rhs.match(/^(\w+\.([ifu])) (<<|>>|[-+*\/<&^]) (\w+\.([ifu]))$/))) {
        const [,a,type,op,b,other]=m;
        if(type!==other||!(type==='f'?['+','-','*','/','<']:['+','-','*','&','^','<<','>>','<']).includes(op))
          throw Error('unsupported operands '+line);
        emit(type==='f'?'f'+operations.get(op):op==='<'?(type==='u'?'sltu':'slt'):op==='>>'&&type==='i'?'sar':operations.get(op),d,reg(a),reg(b));
      } else emit('mov',d,reg(rhs));
    }
  }
  return [...out,' g.end',name+'End:',''].join('\n');
}

export function data(text) {
  const out=[];
  const rest=text.replace(/const\s+(Ball|float|unsigned char|unsigned int)\s+(\w+)\[\]\s*=\s*\{([\s\S]*?)\};/g,(_,type,name,body)=>{
    out.push(name+':');
    if(type==='Ball') {
      const extra=body.replace(/\{([^{}]*)\}/g,(_,row)=>{
        const v=row.split(',').map(x=>x.trim());
        if(v.length!==8||!v.every(x=>x&&Number.isFinite(Number(x)))) throw Error('invalid ball '+row);
        out.push('.float '+v.slice(0,7).join(', '),'.word '+v[7]);
        return '';
      });
      if(extra.replace(/[\s,]/g,'')) throw Error('invalid array '+name);
    } else {
      const v=body.trim().replace(/,$/,'').split(',').map(x=>x.trim());
      if(type==='float') {
        if(v.some(x=>!x||!Number.isFinite(Number(x)))) throw Error('invalid float in '+name);
        out.push('.float '+v.join(', '));
        return '';
      }
      const byte=type==='unsigned char';
      if(v.some(x=>! /^\d+$/.test(x)||Number(x)>(byte?255:4294967295))) throw Error('invalid number in '+name);
      out.push((byte?'.byte ':'.word ')+v.join(', '));
    }
    return '';
  });
  if(rest.trim()||!out.length) throw Error('expected const arrays');
  return [...out,out[0].slice(0,-1)+'End:',''].join('\n');
}
