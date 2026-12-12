import {link} from './library.mjs';
// MiniC for the DB32 CPU. No host compilation or runtime library.
import {readFileSync, writeFileSync} from 'node:fs';
import {pathToFileURL} from 'node:url';

const precedence = new Map(['|','^','&','== !=','< <= > >=','<< >>','+ -','*']
  .flatMap((group,i)=>group.split(' ').map(op=>[op,i+1])));
const ops = new Map(Object.entries({
  '+':'add','-':'sub','*':'mul','&':'and','|':'or','^':'xor','<<':'shl','>>':'sar',
  '<':'slt','>':'slt','<=':'slt','>=':'slt','==':'xor','!=':'xor'
}));

export function compile(source) {
  const token = /\s+|\/\/[^\n]*|\/\*[\s\S]*?\*\/|0[xX][0-9a-fA-F]+|\d+|[a-zA-Z_]\w*|==|!=|<=|>=|<<|>>|./gy;
  const tokens = [...source.matchAll(token)].filter(m=>!/^(\s|\/\/|\/\*)/.test(m[0]));
  let pos=0, id=0;
  const peek=()=>tokens[pos]?.[0];
  function fail(msg) {
    const pre=source.slice(0,tokens[pos]?.index ?? source.length);
    throw new Error(pre.split('\n').length+':'+(pre.length-pre.lastIndexOf('\n'))+': '+msg);
  }
  function accept(s) { if(peek()!==s) return false; pos++; return true; }
  function need(s) { if(!accept(s)) fail('expected '+s+', got '+(peek()??'EOF')); }
  function name() {
    if(!/^[a-zA-Z_]/.test(peek()??'') || /^(int|main|if|else|do|while|return|extern|void|load|store|store8|wfi)$/.test(peek()))
      fail('expected identifier');
    return tokens[pos++][0];
  }
  const vars=new Map(), symbols=new Set();
  const out=['.profile dynamic-1','.entry start','start:'];
  const emit=s=>out.push('    '+s);
  const label=()=> 'mc_'+(++id);
  const mark=l=>out.push(l+':');
  const reg=n=>{if(n>14) fail('expression needs too many registers'); return 'r'+n;};
  function local(n) {if(!vars.has(n)) fail('unknown variable '+n); return vars.get(n);}
  function memory(byte=false) {
    need('(');
    const base=local(name());
    need(',');
    const offset=expr();
    if(typeof offset!=='number'||(!byte&&offset%4)||offset < -32768||offset>32767)
      fail('expected aligned signed 16-bit byte offset');
    return offset+'('+base+')';
  }
  function atom() {
    if(accept('(')) {const v=expr(); need(')'); return v;}
    if(accept('-')) {const v=atom(); return typeof v==='number'?(-v|0):{op:'-',a:0,b:v};}
    if(accept('load')) {const address=memory(); need(')'); return {address};}
    if(/^\d/.test(peek()??'')) {
      const s=peek();
      if(/^0\d/.test(s)||Number(s)>0xffffffff) fail('expected 32-bit decimal or hex integer');
      pos++; return Number(s)|0;
    }
    const n=name();
    return symbols.has(n)?{symbol:n}:{r:local(n)};
  }
  function expr(min=1) {
    let a=atom();
    while(precedence.get(peek())>=min) {
      const op=tokens[pos++][0], b=expr(precedence.get(op)+1);
      if(op==='-' && a.symbol && b.symbol && !a.symbol.includes('-') && !b.symbol.includes('-'))
        a={symbol:a.symbol+'-'+b.symbol};
      else a={op,a,b};
    }
    return a;
  }
  // Locals are permanent. Evaluate trees in temporary registers above them.
  function value(v,t) {
    if(v.r) return v.r;
    if(v===0) return 'r0';
    const dst=reg(t);
    generate(v,dst,t);
    return dst;
  }
  function generate(v,dst,t=11) {
    if(typeof v==='number') {
      if(v>=-32768 && v<=32767) emit('addi '+dst+',r0,'+v);
      else if(v>=0 && v<=65535) emit('ori '+dst+',r0,'+v);
      else if(!(v&4095)) emit('lui '+dst+','+(v>>>12));
      else emit('li '+dst+','+(v>>>0));
    } else if(v.r) {if(dst!==v.r) emit('mov '+dst+','+v.r);}
    else if(v.address) emit('lw '+dst+','+v.address);
    else if(v.symbol) emit('li '+dst+','+v.symbol);
    else {
      const {op,a,b}=v;
      let x=value(a,t);
      if(['&','|','^'].includes(op)&&typeof b==='number'&&b>=0&&b<=65535) {
        emit(ops.get(op)+'i '+dst+','+x+','+b); return;
      }
      let y=value(b,t+Number(x==='r'+t));
      if(['>','<='].includes(op)) [x,y]=[y,x];
      emit(ops.get(op)+' '+dst+','+x+','+y);
      if(op==='=='||op==='!=') emit('sltu '+dst+',r0,'+dst);
      if(['==','<=','>='].includes(op)) emit('xori '+dst+','+dst+',1');
    }
  }
  function condition() {need('(');const v=expr();need(')');return v;}
  function branch(v,truth,target) {
    if(typeof v==='number') {if(Boolean(v)===truth) emit('j '+target);return;}
    if(v.op==='=='||v.op==='!=') {
      const x=value(v.a,11),y=value(v.b,12);
      emit(((v.op==='==')===truth?'beq ':'bne ')+x+','+y+','+target);
    } else emit((truth?'bne ':'beq ')+value(v,11)+',r0,'+target);
  }
  function block(top=false) {
    need('{');
    while(!accept('}')) {
      if(top && accept('int')) {
        const n=name();
        if(vars.has(n)||symbols.has(n)) fail('duplicate '+n);
        if(vars.size===10) fail('at most 10 locals');
        need('='); const v=expr(); need(';');
        const r=reg(vars.size+1);
        vars.set(n,r); generate(v,r);
      } else statement();
    }
  }
  function statement() {
    if(peek()==='{') return block();
    if(accept('while')) {
      const start=label(),end=label();
      const v=condition(); mark(start); branch(v,false,end); statement(); emit('j '+start);
      if(typeof v!=='number'||!v) mark(end);return;
    }
    if(accept('do')) {
      const start=label();mark(start);statement();need('while');branch(condition(),true,start);
    } else if(accept('if')) {
      const other=label();branch(condition(),false,other);statement();
      if(accept('else')) {const end=label();emit('j '+end);mark(other);statement();mark(end);}
      else mark(other);
      return;
    } else if(accept('wfi')) {need('(');need(')');emit('wfi');}
    else if(accept('store8')) {
      const addr=memory(true);need(',');const r=value(expr(),11);need(')');emit('sb '+r+','+addr);
    } else if(accept('store')) {
      const addr=memory();need(',');const r=value(expr(),11);need(')');emit('sw '+r+','+addr);
    } else if(accept('return')) {generate(expr(),'r1');emit('halt');}
    else {const r=local(name());need('=');generate(expr(),r);}
    need(';');
  }
  while(accept('extern')) {
    need('int');
    do {const n=name();if(symbols.has(n)) fail('duplicate '+n);symbols.add(n);} while(accept(','));
    need(';');
  }
  while(peek()==='int' && tokens[pos+1]?.[0]!=='main') {
    need('int');
    do {
      const n=name();
      if(vars.has(n)||symbols.has(n)) fail('duplicate '+n);
      if(vars.size===10) fail('at most 10 register variables');
      vars.set(n,reg(vars.size+1));
    } while(accept(','));
    need(';');
  }
  need('int');need('main');need('(');accept('void');need(')');block(true);
  if(peek()) fail('unexpected token '+peek());
  if(!/^    (j |halt$)/.test(out.at(-1))) emit('halt');
  return out.join('\n')+'\n';
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const [src,dst,lib]=process.argv.slice(2);
  try {
    if(!src||!dst) throw Error('node cc.mjs input.c output.asm [kernels.asm]');
    const asm=link(src,compile);
    writeFileSync(dst,asm+(lib?readFileSync(lib,'utf8'):''));
  } catch(e) {console.error((src??'minic')+':'+e.message);process.exitCode=1;}
}
