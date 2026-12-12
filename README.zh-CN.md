# PelicanCoast · DB32 Game Studio

**原作者与原站**　[Janek Mann 的 DemoBench](https://demobench.janekm.com/) · [作者主页](https://github.com/janekm) · [原始引擎](https://github.com/janekm/demobench) · [Agent Kit](https://github.com/janekm/demobench-agent-kit)

[English](README.md) · **简体中文**

在同一个工作台里写 MiniC、生成 DB32 卡带、对照参考引擎并试玩。项目从 [Sunspin 鹈鹕骑行](docs/SUNSPIN.md) 的手写汇编起步，现有 **9 个 MiniC 视听项目和 1 个实时游戏**。Studio 限制每个卡带文件不超过 **4096 字节，含 32 字节头**。编译器、宿主、依赖和录制视频单独计算。

## 一分钟认识 DB32 Studio

https://github.com/user-attachments/assets/81f8cca2-b3eb-490e-a356-c045bc5921ef

英文字幕与配乐。前 6 秒展示原站，随后介绍我们开发的 MiniC 编译器、C 虚拟机、编辑器和实时输入。配乐选自《Infinity Engine》的《Abyssal》。

## 演示画廊

展开片名即可在 GitHub 页面内播放有声视频。Flux Gate 展示碰撞、重开和通关。两部长篇各节选 24 秒，其他视听作品展示一个循环。

![Sunspin](docs/media/sunspin.gif)

**Sunspin · 3695 B** · [MiniC](minic/coast/main.c) · [原始汇编](demo.asm) · [静帧](docs/media/sunspin.png)

<details>
<summary>▶ Sunspin · 8.5 s</summary>

https://github.com/user-attachments/assets/9d710691-a0da-45f1-ace9-a9f980fa13e7

</details>

| 游戏与图形 | 空间与节奏 | 场景与入门 |
| :---: | :---: | :---: |
| ![Flux Gate](docs/media/flux.png)<br>**Flux Gate** · 2462 B · [源码](minic/demos/flux/main.c) | ![Infinity Engine](docs/media/infinity.png)<br>**Infinity Engine** · 3849 B · [源码](minic/demos/infinity/main.c) | ![Tidal Ark](docs/media/ark.png)<br>**Tidal Ark** · 4008 B · [源码](minic/demos/ark/main.c) |
| ![Lumen](docs/media/lumen.png)<br>**Lumen** · 2011 B · [源码](minic/demos/lumen/main.c) | ![Basalt](docs/media/basalt.png)<br>**Basalt** · 1825 B · [源码](minic/demos/basalt/main.c) | ![Orbit](docs/media/orbit.png)<br>**Orbit** · 2012 B · [源码](minic/demos/orbit/main.c) |
| ![Afterglow](docs/media/afterglow.png)<br>**Afterglow** · 2212 B · [源码](minic/demos/afterglow/main.c) | ![Prism](docs/media/prism.png)<br>**Prism** · 1905 B · [源码](minic/demos/prism/main.c) | ![Starter](docs/media/starter.png)<br>**Starter** · 1028 B · [源码](minic/demos/starter/main.c) |

<details>
<summary>▶ Flux Gate · 15.2 s</summary>

https://github.com/user-attachments/assets/fdbbe286-a9d1-46ee-aa6d-ab5b16e58e9f

</details>

<details>
<summary>▶ Infinity Engine · 24 s</summary>

https://github.com/user-attachments/assets/7cd0486a-1d1e-4bc8-be75-ef3b3e861e70

</details>

<details>
<summary>▶ Tidal Ark · 24 s</summary>

https://github.com/user-attachments/assets/6972f81e-b5b3-4f7b-aae9-b0a4d51e3c0a

</details>

<details>
<summary>▶ Lumen · 8.5 s</summary>

https://github.com/user-attachments/assets/564d5758-321a-411b-a310-6eb727109a20

</details>

<details>
<summary>▶ Basalt · 8.5 s</summary>

https://github.com/user-attachments/assets/9ed631fb-a8a4-4738-a28e-86750f986bda

</details>

<details>
<summary>▶ Orbit · 8.5 s</summary>

https://github.com/user-attachments/assets/dbcb9a16-bdd8-4192-a2db-9fc6e6e26a53

</details>

<details>
<summary>▶ Afterglow · 8.5 s</summary>

https://github.com/user-attachments/assets/a487ea39-8fed-460a-9d82-3037451cd5b8

</details>

<details>
<summary>▶ Prism · 4.3 s</summary>

https://github.com/user-attachments/assets/aa9c2e6e-daee-404e-b5a9-0c729f038ef0

</details>

<details>
<summary>▶ Starter · 8.5 s</summary>

https://github.com/user-attachments/assets/357a2cd7-8a6e-415c-b416-3e5332da8892

</details>

## 开发工作台

![Studio 中的 Flux Gate 源码和游戏画面](studio/ui.png)

## 从源码开始

所有命令从含 `dev.ps1` 的仓库根目录执行。完整工作台面向 Windows x86-64。安装 Git、Node.js 22+、带 `py -3` 启动器的 Python 3、MinGW-w64 的 x86-64 GCC 和 curl.exe。使用 Windows PowerShell 5.1，无需 npm 安装。首次恢复依赖需要访问 GitHub。先关闭同一目录下正在运行的工作台和播放器。

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\dev.ps1 all
.\DB32-Studio.exe
```

| dev.ps1 参数 | 操作 |
|---|---|
| `setup` | 按 [dependencies.json](dependencies.json) 检出三个 Git 版本，校验 wgpu-native ZIP 和许可证，合并 CUI 源码，构建 TinyCC |
| `build` | 复用本地依赖，生成宿主、播放器、游戏测试程序、Sunspin 和 10 个 Studio 项目的卡带 |
| `test` | 在构建后运行编译器、库、工作台、游戏以及 C VM 与 WASM 的回归测试 |
| `all` | 顺序执行 setup、build、test |
| `cross` | 需额外安装 Zig。生成 Linux 静态 CLI 和 TinyCC 交叉目标，见下文 |
| `package` | 构建和测试后生成本地开发包 `DB32-Game-Studio/`。已有同名目录时会停止，以保护里面的项目 |

已解压开发包可直接参阅 [Studio 使用手册](studio/README.md)。包内的依赖是为本地运行整理的子集。源码检出时请使用上面的恢复命令。远端版本和本地工作副本不一致时，setup 会停止，保留已有目录。

## 先玩一局，再改游戏

- 双击 `Play-Flux.cmd` 或在 Studio 选择 **flux → Run game**。回车开始，A/D 或左右键移动，空格加速，也可按住鼠标左键拖动。穿过十道门通关。R 重置，P 暂停，Esc 退出。失焦时自动暂停。
- **+ Game** 建立可拾取目标的模板。编辑 `main.c` 后按 **Build**，再按 **F5**。仅保存源码不会更新卡带。**New** 建立视听 Demo。
- **Verify** 重新编译并比较前 32 帧 RGB24 和 PCM16。游戏的此项验证使用无输入状态。交互测试另由 [test_game.c](native/test_game.c) 驱动。
- 已构建的游戏可单独运行，无需 Node.js。只打开可信项目，同一目录一次运行一个工作台，避免并发写入 `studio/out/`。

| 源码入口 | 作用 |
|---|---|
| [Flux Gate](minic/demos/flux/main.c) · [新游戏模板](minic/templates/game/main.c) | 2462 B 的过门游戏和 1279 B 的拾取示例 |
| [Pelican Coast](minic/COAST.md) · [汇编版](demo.asm) | 对照程序化建模、相机、射线求交和声音合成 |
| [Starter 与视听库](minic/DEMOS.md) · [Lumen](minic/demos/lumen/scene.c) · [Basalt](minic/demos/basalt/scene.c) | 练习 GPU 像素程序与 SPU 曲谱 |
| [Tidal Ark](minic/demos/ark/README.md) · [Infinity Engine](minic/demos/infinity/README.md) | 长篇巡游。Studio 默认预览开头 512 帧，完整录制另需 FFmpeg |
| [编译器](minic/README.md) · [原生公共接口](native/db32.h) · [工作台](studio/main.c) | 扩展语言、移植 VM 或调整界面 |

## 技术来源与本项目增补

下表链接到实际采用的上游版本、规范或接口文档。依赖源码及预编译 DLL 不重复纳入本项目的 Git 索引。

| 技术来源 | 上游提供 | 本项目实现 |
|---|---|---|
| [DemoBench 机器规范](https://github.com/janekm/demobench-agent-kit/blob/d70503df4478b030c61bf0d031b55afb99d84695/references/machine.md) · [GPU](https://github.com/janekm/demobench-agent-kit/blob/d70503df4478b030c61bf0d031b55afb99d84695/references/gpu.md) · [SPU](https://github.com/janekm/demobench-agent-kit/blob/d70503df4478b030c61bf0d031b55afb99d84695/references/spu.md) | 指令集、内存映射、扫描时序和 WASM 参考引擎 | [C11 虚拟机](native/db32.c) 实现 CPU、分组计算、视频和音频调度。[对照测试](native/check.mjs) 逐像素、逐样本核对 |
| [标准压缩](https://github.com/janekm/demobench-agent-kit/blob/d70503df4478b030c61bf0d031b55afb99d84695/references/packing.md) · [研究压缩](https://github.com/janekm/demobench-agent-kit/blob/d70503df4478b030c61bf0d031b55afb99d84695/references/packing-research.md) | 汇编链接、压缩工具和解压桩 | [MiniC 前端](minic/cc.mjs)、[模块展开](minic/library.mjs)、[计算内核编译](minic/compute.mjs)、[构建与发布](studio/work.mjs)。Infinity 使用研究压缩。规范允许 4096 B 载荷，Studio 在发布前额外检查整个文件 |
| [CUI](https://github.com/yappologistic/CUI/tree/5f1f2f0439cbe31f2b42175553859ded51610ac4) · [wgpu-native 官方 Release v29.0.1.1](https://github.com/gfx-rs/wgpu-native/releases/tag/v29.0.1.1) | 编辑器控件、软件光栅化以及 WebGPU C 接口 | [CUI 适配](studio/cui_tcc.c) 和 [WebGPU 呈现](studio/present.c) 将 BGRA 画布通过纹理和全屏三角形显示，支持 `--software` 回退。DB32 图形指令由 VM 运算 |
| [TinyCC mob 镜像](https://github.com/TinyCC/tinycc/tree/79ba990875c3c316f8cd06672896063e38f40887) · [Zig 交叉编译](https://ziglang.org/learn/overview/) | TinyCC 已有 [ARM](https://github.com/TinyCC/tinycc/blob/79ba990875c3c316f8cd06672896063e38f40887/arm-gen.c)、[ARM64](https://github.com/TinyCC/tinycc/blob/79ba990875c3c316f8cd06672896063e38f40887/arm64-gen.c)、[RISC-V 64](https://github.com/TinyCC/tinycc/blob/79ba990875c3c316f8cd06672896063e38f40887/riscv64-gen.c) 后端 | [TinyCC 构建 Windows 工作台](studio/build.ps1)，[GCC 构建实时播放器](native/build.ps1) 和默认批量渲染器。设置 `$env:DB32_TCC='1'` 可切换后台 VM。Linux 交叉构建复用上游后端和 Zig 链接器 |
| [Win32 waveOutWrite](https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveoutwrite) · [Unicorn](https://www.unicorn-engine.org/) | PCM 输出和多架构指令模拟 | [实时窗口](native/live.h) 使用 GDI、音频队列和 60 Hz 游戏循环。[指令测试](native/isa.py) 载入 ELF 直接调用 VM 函数 |

### 游戏输入扩展

[游戏库](minic/lib/game.h) 提供双缓冲、调色板、裁剪矩形、5×5 精灵和碰撞检测。[音乐模块](minic/lib/game_music.h) 复用 SPU 播放曲谱。交互是本项目的宿主扩展。调用 `db_load` 后，前端先调用 `db_input(vm, mask, x, y)`，再以 60 Hz 调用 `db_frame`。一次帧间的多次按下和释放会累积。没有调用输入 API 的程序不会被写入这段 RAM。

| RAM 地址 | MiniC 读取方式 | 内容 |
|---|---|---|
| `0x2c000` | `load(pad, HELD)` | 当前按键位图 |
| `0x2c004` | `load(pad, PRESSED)` | 帧间按下的键 |
| `0x2c008` | `load(pad, RELEASED)` | 帧间释放的键 |
| `0x2c00c` | `load(pad, POINTER)` | 低 8 位为 x，次低 8 位为 y，画面外为 65535 |

原版 WASM 可以验证游戏在无输入时的视听输出。实时试玩需使用提供上述接口的宿主。当前图形工作台和实时窗口只在 Windows x86-64 提供。

## 验证与移植

```powershell
# 在 build 后运行。全量音画对照需要更长时间
node studio/work.mjs verify flux
.\native\test_game.exe
node native/check.mjs db32.exe --full

# 可选。先完成 all，再安装 Zig 和 Python 测试依赖
powershell -NoProfile -ExecutionPolicy Bypass -File .\dev.ps1 cross
py -3 -m pip install --target native/test-tools unicorn==2.1.4 pyelftools==0.33
py -3 native/isa.py --game
py -3 native/isa.py --game --tiny
```

- 默认回归逐项比较 9 张视听卡带各 16 帧的 RGB、PCM、调度次数和峰值 GPU ticks。加 `--full` 后 Lumen 和 Basalt 扩展到各 528 帧。结果在 `artifacts/native/`。Studio 测试故意输入语法错误和 4097 字节文件，用于验证失败回退，以最后的 PASS 和退出码为准。
- Zig cc 构建 x86-64、ARM32 hard-float、ARM64 和 RISC-V 64 的静态 Linux CLI。TinyCC 另生成后三种架构的 VM 目标文件，交给 Zig 编译命令行入口并链接 musl。指令模拟检查 ELF 中的函数和游戏状态，不覆盖 Linux 启动、真机图形和音频驱动。
- Linux 本机构建核心可运行 `cc -std=c11 -O3 -ffp-contract=off -fno-fast-math native/db32.c native/cli.c -lm -o native/db32`，再用 `./native/db32 minic/demos/flux/cart.db32 60 out.rgb out.wav` 离线运行已生成的卡带。

## 仓库与发行内容

Git 保存源文件、锁定版本、构建脚本、文档、工作台截图及 docs/media 中的演示视频与预览图。生成的卡带、原始录制、缓存、依赖目录及发行包由 [.gitignore](.gitignore) 排除。开发包会复制本地项目和部分第三方源码、二进制及许可证，分享前请检查自建项目和各上游的再分发许可。CUI 见 `CUI/LICENSE`，TinyCC 见 `tinycc/COPYING`，wgpu-native 见 `wgpu/LICENSE.MIT` 和 `wgpu/LICENSE.APACHE`。DemoBench 工具包请按其[上游仓库](https://github.com/janekm/demobench-agent-kit)的使用条件处理。
