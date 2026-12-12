# DB32 Studio

以下说明适用于已构建的开发包。使用源码时先在项目根目录执行 `powershell -ExecutionPolicy Bypass -File dev.ps1 all`。在可写目录解压，Windows x86-64 上安装 Node.js 22 或更新版，并让 node.exe 位于 PATH 中。双击 DB32-Studio.exe。无需 npm 安装。工作台使用英文界面，源码输入和剪贴板以 ASCII 为主。每个目录同时运行一个工作台，后台任务共用 studio/out。只打开可信项目。

## 小游戏引擎

双击 Play-Flux.cmd 即可在 Windows x86-64 试玩。独立游戏窗口无需 Node.js。也可以打开 DB32-Studio.exe，选 flux，点 Run game 或按 F5。修改源码后先 Build。游戏在独立的原生窗口中实时运行，Studio 使用 WebGPU 显示编辑器和预览，游戏窗口使用 GDI 和 waveOut。项目中有 game.json 就进入游戏模式。也可以指定 native\DB32-Player.exe minic/demos/flux/cart.db32 --live。只有游戏模式会向 RAM 写入输入快照。

Flux Gate 的目标是连续穿过十道门。按回车开始或重玩，左右方向键或 A/D 横移，空格加速，按住鼠标左键拖动可直接定位。上方亮格表示进度。R 重置，P 暂停，Esc 关闭。窗口失焦自动暂停并清除按键。

### 开发

点 + Game 新建一个收集星星的项目，点 Build 再按 F5。方向键移动或用鼠标定位。模板在 minic/templates/game。游戏使用 160×120、8 位索引色、双缓冲和 60 Hz 固定时间步。游戏逻辑和音乐都在卡带内。手动创建可执行 node studio/work.mjs game mygame，再执行 node studio/work.mjs verify mygame。Verify 比较无操作时的 32 帧音画。交互走原生窗口，命令行 work.mjs play 只会离线渲染。

minic/lib/game.h 提供 game_init、palette、clear_screen、box、sprite5、overlaps、flip_screen。box 进行边界裁剪，sprite5 以低位优先绘制 5×5 位图，超出屏幕则跳过。overlaps 的矩形碰撞结果放在 row。ptr、row、end 是绘图临时寄存器。游戏还可定义三个常驻整数，更多状态可用 load(state, 字节偏移) 和 store。state 位于 0x2c040，音乐缓冲从 0x2c200 开始。MiniC 支持整数 #define 和 store8。音频见 minic/lib/game_music.h。

| MiniC | 对应值 |
|---|---|
| load(pad, HELD) | 当前按住的键 |
| load(pad, PRESSED) | 本帧按下的键 |
| load(pad, RELEASED) | 本帧释放的键 |
| load(pad, POINTER) | x 在低 8 位，y 在高 8 位，画面外为 65535 |

按位组合 LEFT=1、RIGHT=2、UP=4、DOWN=8、FIRE=16（空格或 Z）、BACK=32（X 或 R）、START=64（回车）、SELECT=128（Shift）、CLICK=256。方向也支持 WASD。

移植时在 db_load 后调用 db_input(vm, mask, x, y)，接着按每秒 60 次调用 db_frame。输入发生时可多次提交，短按和释放会同时记录。快照占用 RAM 0x2c000 起的 16 字节。未调用 db_input 时不会写入这段内存。db_peek 可在调试时读取 RAM。游戏扩展使用宿主注入，原版 WASM 不提供实时输入。

### 游戏测试

在根目录运行 native\test_game.exe，覆盖点击、长按、释放、组合键、鼠标、撞门、重开、十门通关及再次开始。重编译使用 gcc -O3 -ffp-contract=off native/db32.c native/test_game.c -o native/test_game.exe。重建原生播放器使用 powershell -ExecutionPolicy Bypass -File native/build.ps1。在 native 内用 py -3 isa.py --game 及 py -3 isa.py --game --tiny 复核三种目标各 12 帧的输入和位置。有关依赖见后文。游戏卡带 2462 字节，模板卡带 1279 字节。

## Demo 使用

- 右上选择项目，左上切换源文件。New 从模板建立 sketch1、sketch2 等项目。Ctrl+S 或 Save 保存当前文件，保存后才能切换文件。
- Build 自动保存，编译 main.c 并压缩，运行 18 帧检查可执行性。成功后更新项目中的 cart.db32，coast 使用 minic/coast/coast.db32。卡带含头总长上限为 4096 字节。工具、宿主、视频和缓存单独计算。
- Verify 自动保存并重新编译，将原生 VM 的前 32 帧 RGB24 和 PCM16 与 demo-bench 的 WASM 逐项比较。失败时保留原卡带。编译报错看底栏，完整错误可在根目录执行 node studio/work.mjs verify lumen。
- Play 播放上次成功构建的卡带，先预渲染，跳过启动的 16 帧并循环播放。再次播放相同卡带可复用上次缓存。Stop 停止。Lumen 水母和 Basalt 柱阵各 512 帧，约 8.53 秒。长篇 Ark、Infinity 仅预览开头 512 帧，完整巡游见相应项目的 capture.mjs。预览长度可通过项目的 demo.json 中 frames 设置，范围 1 到 3584。
- 界面使用 CUI 软件光栅化，官方 wgpu-native 通过纹理和全屏三角形呈现。DB32 的图形和声音均由 C 虚拟机运算。无合适适配器时回退 GDI，也可启动 DB32-Studio.exe --software。保留同目录 DLL。
- 卡带源码是 MiniC-DB32 方言，语法与库见 minic/README.md、minic/lib 和示例。Node.js 负责前端、压缩和参考校验。TinyCC 编译 Windows 工作台、内嵌 C VM 和 native/tcc-host.exe。默认后台批量渲染使用同源 GCC 优化版 native/db32.exe。设置环境变量 DB32_TCC=1 可将后台渲染也切换到 TinyCC 版。

## 重建及测试

在项目根目录使用 PowerShell。包内包含本地 TinyCC、交叉编译器和头文件。

```powershell
powershell -ExecutionPolicy Bypass -File studio/build.ps1
node studio/test.mjs
node studio/work.mjs build lumen
node studio/work.mjs verify basalt
node studio/work.mjs play lumen
Set-Location native
gcc -std=c11 -O3 -ffp-contract=off -fno-fast-math db32.c cli.c -lm -o db32.exe
node check.mjs db32.exe --full
.\db32.exe ../minic/demos/lumen/cart.db32 528 out.rgb out.wav
```

视频为 160×120 RGB24、60 Hz，音频为 48 kHz 双声道 WAV。完整回归覆盖两张新卡带各 528 帧和其余七张各 16 帧，报告位于 artifacts/native。native/DB32-Player.exe 是可选的独立 Windows 播放器，可将卡带拖到其图标上。

## Linux 宿主

native/db32-目标名 是 Zig cc 构建的静态 Linux CLI。tiny-目标名 使用 TinyCC 生成 VM 核心目标文件，再由 Zig 编译命令行入口并链接 musl。图形工作台为 Windows x86-64 版。Linux 可直接使用同一份 .db32，例为 ./db32-aarch64-linux-musl cart.db32 32 image.rgb audio.wav。若 ZIP 解压后执行位丢失，先 chmod +x 对应文件。

如需 Linux 交叉目标，在源码根目录安装 Zig 并执行 `powershell -ExecutionPolicy Bypass -File dev.ps1 cross`，然后在 native 目录运行测试。指令模拟仅运行 ELF 中 db_load、db_frame、db_rgb 并核对画面，不覆盖物理硬件、操作系统启动或声卡。

```powershell
powershell -ExecutionPolicy Bypass -File cross.ps1
powershell -ExecutionPolicy Bypass -File tiny-cross.ps1
powershell -ExecutionPolicy Bypass -File tiny-link.ps1
py -3 -m pip install --target ./test-tools unicorn==2.1.4 pyelftools==0.33
py -3 isa.py
py -3 isa.py --tiny --quick
py -3 isa.py --tiny
```

原生核心接口见 native/db32.h。Linux 本地构建可用 cc -std=c11 -O3 -ffp-contract=off -fno-fast-math db32.c cli.c -lm -o db32。请保持 IEEE binary32 运算。

## 复核结果

| 项目 | 卡带字节数 | Windows x86-64 原生 VM 对照 WASM 的帧数 |
| --- | ---: | ---: |
| Lumen | 2011 | 528 |
| Basalt | 1825 | 528 |
| Starter | 1028 | 16 |
| Afterglow | 2212 | 16 |
| Prism | 1905 | 16 |
| Orbit | 2012 | 16 |
| Pelican Coast | 3695 | 16 |
| Tidal Ark | 4008 | 16 |
| Infinity Engine | 3849 | 16 |

运行完整回归后，RGB、PCM 和卡带 SHA-256 位于 artifacts/native/full.json。单独运行 Verify 每次检查 32 帧。studio/test.mjs 在临时项目中测试完整操作，并故意触发语法错误和超限错误，最后应显示 PASS。不要在 UI 正在构建时运行它。

跨架构结果文件名以 db32- 或 tiny- 区分编译器。常规测试检查两张新卡带的前 16 帧，--quick 在 Windows 上将前 6 帧和 native/db32.exe 对照。模拟器的每次函数调用最多运行 300 秒，完整测试可能耗时较长。

## 依赖来源

- [wgpu-native v29.0.1.1](https://github.com/gfx-rs/wgpu-native/releases/tag/v29.0.1.1)，wgpu-windows-x86_64-msvc-release.zip，SHA256 为 7E67D7445C42AEB85E30F88930FD8D7D83EE769E3390AEB1ADA75EBF3CF78132。许可证见 wgpu。
- [CUI](https://github.com/yappologistic/CUI/tree/5f1f2f0439cbe31f2b42175553859ded51610ac4)，MIT，见 CUI/LICENSE。studio/vendor 是 tools/amalgamate.py 生成的 C 源文件。
- [TinyCC](https://github.com/TinyCC/tinycc/tree/79ba990875c3c316f8cd06672896063e38f40887)，源码与许可见 tinycc。Windows 版在 tinycc/win32 运行 build-tcc.bat -c "gcc -O1" -t x86_64。交叉编译器在 tinycc 目录运行 gcc -O1 -s -static -DTCC_TARGET_ARM64 -o win32/arm64-tcc.exe tcc.c。RISC-V 改用 TCC_TARGET_RISCV64、riscv64-tcc.exe。ARM32 改用 TCC_TARGET_ARM、arm-tcc.exe 并加 -DTCC_ARM_EABI -DTCC_ARM_VFP -DTCC_ARM_HARDFLOAT。
- [demo-bench agent kit](https://github.com/janekm/demobench-agent-kit/tree/d70503df4478b030c61bf0d031b55afb99d84695) 的压缩器和参考引擎放在 kit 内，供本项目本地开发验证。
