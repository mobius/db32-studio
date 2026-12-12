import {cpSync,existsSync,mkdirSync,readdirSync,copyFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import {dirname,basename} from 'node:path';
process.chdir(fileURLToPath(new URL('../',import.meta.url)));
const root='DB32-Game-Studio/';
if(existsSync(root))throw Error('Move the existing release first to preserve user projects.');
function add(p,filter=()=>true){
 mkdirSync(dirname(root+p),{recursive:true});
 cpSync(p,root+p,{recursive:true,filter});
}
for(const p of ['dependencies.json','demo.asm','demo.db32','minic/kernels.asm','Play-Flux.cmd','DB32-Studio.exe','wgpu_native.dll','wgpu/include','wgpu/LICENSE.MIT','wgpu/LICENSE.APACHE','CUI/LICENSE','artifacts/native'])add(p);
add('tinycc',p=>basename(p)!=='.git');
add('native',p=>!['test-tools','zigcache','__pycache__'].includes(basename(p))&&!/\.(rgb|wav|o)$/.test(p));
add('studio',p=>!/\.(o|def|exe|bgra)$/.test(p)&&!['out','cui_single.h','test.c'].includes(basename(p)));
for(const f of readdirSync('studio/out'))if(f.endsWith('.poster'))add('studio/out/'+f);
add('minic',p=>!/\.(listing|asm|bin|html)$/.test(p)&&!['generated.db32','cart.json','generated.json','coast.json'].includes(basename(p)));
for(const p of ['kit/scripts','kit/assets/engine/scripts','kit/assets/engine/tools','kit/assets/engine/web/machine.wasm','kit/package.json','kit/manifest.json'])add(p);
copyFileSync('studio/README.md',root+'README.md');
