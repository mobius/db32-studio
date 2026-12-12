// Parse scalar floating point expressions. Unnamed temps grow down from g31.
// Values are freed at their last use within the current assignment.
export function floatExpr(text,dst,reg,emit,firstFree) {
  const tokens=text.match(/\w+\.f|\d+(?:\.\d+)?|[A-Za-z_]\w*|[^\s]/g)??[];
  let p=0;
  const prec={'+':1,'-':1,'*':2,'/':2};
  const fn=new Map([['sqrtf','sqrt'],['rsqrtf','rsqrt'],['fmaxf','fmax'],['fminf','fmin']]);
  const ops={'+':'fadd','-':'fsub','*':'fmul','/':'fdiv'};
  function need(s){if(tokens[p++]!==s) throw Error('expected '+s+' in '+text);}
  function parse(min=1) {
    const t=tokens[p++];
    let node;
    if(t==='(') {node=parse();need(')');}
    else if(t==='-') node={op:'fsub',args:['zero.f',parse(3)]};
    else if(fn.has(t)) {
      need('(');
      const args=[parse()];
      if(t==='fmaxf'||t==='fminf') {need(',');args.push(parse());}
      need(')');node={op:fn.get(t),args};
    } else if(t&&(/^\d/.test(t)||t.endsWith('.f'))) node=t;
    else throw Error('invalid operand '+t+' in '+text);
    while(prec[tokens[p]]>=min) {
      const op=tokens[p++];
      node={op:ops[op],args:[node,parse(prec[op]+1)]};
    }
    return node;
  }
  const free=[];
  for(let i=firstFree;i<=31;i++) free.push('g'+i);
  function take() {if(!free.length) throw Error('no scratch lanes for '+text);return free.pop();}
  function generate(node,target) {
    if(typeof node==='string') {
      if(node.endsWith('.f')) return reg(node);
      const r=target??take();emit('fli',r,node);return r;
    }
    const args=node.args.map(x=>generate(x));
    for(const r of args) if(Number(r.slice(1))>=firstFree) free.push(r);
    const r=target??take();
    emit(node.op,r,...args);return r;
  }
  const tree=parse();
  if(p!==tokens.length) throw Error('unexpected token in '+text);
  const result=generate(tree,dst);
  if(result!==dst) emit('mov',dst,result);
}
