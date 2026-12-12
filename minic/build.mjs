import {fileURLToPath} from 'node:url';
import {execFileSync} from 'node:child_process';
import {readFileSync} from 'node:fs';
import {createHash} from 'node:crypto';
import assert from 'node:assert/strict';
import {compile} from './cc.mjs';
import {link,inline} from './library.mjs';
import {kernel,data} from './compute.mjs';

process.chdir(fileURLToPath(new URL('.',import.meta.url)));
const run=(...args)=>execFileSync(process.execPath,args,{stdio:'inherit'});
const mode=process.argv[2];
if(mode&&!['--test','--validate'].includes(mode)) throw Error('node build.mjs [--test|--validate]');
run('cc.mjs','coast/main.c','coast/coast.asm');
run('../kit/scripts/compress.mjs','coast/coast.asm','-o','coast/coast.db32','--load','0x2d000');
if(mode==='--validate')
  run('../kit/scripts/validate.mjs','coast/coast.db32','--frames','528','--out','../artifacts/coast-c');
if(mode==='--test') {
  const hash=bytes=>createHash('sha256').update(bytes).digest('hex');
  assert.equal(hash(readFileSync('coast/coast.db32')),'8d5b44fe17daccdf21d505dcb99a21bebd149938b36868092c7a77bfbf97faec');
  const original=link('coast/main.c',compile);
  for(const [file,oldText,newText] of [
    ['model.c','0xd82948','0x3399ff'],
    ['score.c','6569170','6569171'],
    ['renderer.c','0.65','0.64'],
    ['synth.c','0.29','0.27']
  ]) {
    const changed=link('coast/main.c',compile,p=>{
      const text=readFileSync(p,'utf8');
      return p.endsWith(file)?text.replace(oldText,newText):text;
    });
    assert.equal(changed,original.replace(oldText,newText),file);
    assert.notEqual(changed,original);
  }
  assert.throws(()=>inline('static inline void f(void){f();} f();'),/recursive/);
  assert.throws(()=>inline('static inline void f(int a){a = 1;} f(5);'),/read-only/);
  assert.throws(()=>kernel('void bad(void){\nLane x;\nx.f = y.f;\n}'),/unknown lane/);
  assert.throws(()=>data('const unsigned char bad[] = {256};'),/invalid number/);
  console.log('Byte-identical cartridge, 4 module edits and 4 compiler diagnostics verified.');
}
