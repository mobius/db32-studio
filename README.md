# DB32 Game Studio

**Original project by [Janek Mann](https://github.com/janekm) · [DemoBench website](https://demobench.janekm.com/) · [Original engine](https://github.com/janekm/demobench) · [Agent kit](https://github.com/janekm/demobench-agent-kit)**

**English** · [简体中文](README.zh-CN.md)

DB32 Studio is an independent development environment for Janek Mann’s DB32 fantasy computer. Write a game or an audiovisual demo in MiniC, build a cartridge, then compare its output with the original WebAssembly engine. The entire cartridge, including its 32-byte header, must fit in **4,096 bytes**.

## A one-minute tour

https://github.com/user-attachments/assets/81f8cca2-b3eb-490e-a356-c045bc5921ef

The tour opens on the original DemoBench website, then shows our compiler, portable C VM, editor and real-time game controls. The soundtrack is *Abyssal* from *Infinity Engine*.

## Demo gallery

Expand a title to play its video with sound on GitHub. Flux Gate shows a crash, a restart and a winning run. The two long demos have 24-second excerpts. Each shorter demo plays for one loop.

![Sunspin](docs/media/sunspin.gif)

**Sunspin · 3695 B** · [MiniC](minic/coast/main.c) · [Assembly](demo.asm) · [Still](docs/media/sunspin.png)

<details>
<summary>▶ Sunspin · 8.5 s</summary>

https://github.com/user-attachments/assets/9d710691-a0da-45f1-ace9-a9f980fa13e7

</details>

| Games & graphics | Space & rhythm | Scenes & studies |
| :---: | :---: | :---: |
| ![Flux Gate](docs/media/flux.png)<br>**Flux Gate** · 2462 B · [Source](minic/demos/flux/main.c) | ![Infinity Engine](docs/media/infinity.png)<br>**Infinity Engine** · 3849 B · [Source](minic/demos/infinity/main.c) | ![Tidal Ark](docs/media/ark.png)<br>**Tidal Ark** · 4008 B · [Source](minic/demos/ark/main.c) |
| ![Lumen](docs/media/lumen.png)<br>**Lumen** · 2011 B · [Source](minic/demos/lumen/main.c) | ![Basalt](docs/media/basalt.png)<br>**Basalt** · 1825 B · [Source](minic/demos/basalt/main.c) | ![Orbit](docs/media/orbit.png)<br>**Orbit** · 2012 B · [Source](minic/demos/orbit/main.c) |
| ![Afterglow](docs/media/afterglow.png)<br>**Afterglow** · 2212 B · [Source](minic/demos/afterglow/main.c) | ![Prism](docs/media/prism.png)<br>**Prism** · 1905 B · [Source](minic/demos/prism/main.c) | ![Starter](docs/media/starter.png)<br>**Starter** · 1028 B · [Source](minic/demos/starter/main.c) |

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


## Build on Windows x86-64

![The Studio source editor and Flux Gate preview](studio/ui.png)

Install Git, Node.js 22 or later, Python 3 with the `py -3` launcher, MinGW-w64 GCC for x86-64, and `curl.exe`. Run these commands in Windows PowerShell 5.1. The first build needs GitHub access. No npm packages are required.

```powershell
git clone https://github.com/mobius/db32-studio.git
cd db32-studio
powershell -NoProfile -ExecutionPolicy Bypass -File .\dev.ps1 all
.\DB32-Studio.exe
```

Close running copies of Studio and the player before rebuilding. Open only trusted projects. Run one Studio instance per checkout because background jobs share `studio/out/`.

| Task for [dev.ps1](dev.ps1) | What it does |
|---|---|
| `setup` | Fetch the revisions in [dependencies.json](dependencies.json), verify the wgpu-native release archive and license files, generate the CUI amalgamation and build TinyCC. Existing dependency checkouts with a different revision or tracked edits are left in place and setup stops. |
| `build` | Build the hosts, player, game test, original assembly demo and all ten Studio cartridges with the local dependencies. |
| `test` | Run compiler, library, editor workflow, game and reference-engine tests after the build. |
| `all` | Run setup, build and test in sequence. |
| `cross` | Build Linux command-line targets with Zig and TinyCC. Requires Zig on PATH. |
| `package` | After building and testing, create a local development bundle in `DB32-Game-Studio/`. This refuses to overwrite an existing bundle. |

## Play and edit

1. Select **flux → Run game** or run `Play-Flux.cmd`. The standalone player needs no Node.js once built.
2. Press **Enter** to start. Steer with **A/D**, the arrow keys or a mouse drag. Hold **Space** to boost. Clear ten gates to win. **R** resets, **P** pauses and **Esc** exits. Losing focus pauses the game and clears held keys.
3. Choose **+ Game** for a [collectible game template](minic/templates/game/main.c) or **New** for an audiovisual demo. Edit `main.c`, click **Build**, then press **F5**. Saving alone leaves the last built cartridge intact.
4. Choose **Verify** to rebuild and compare the first 32 frames of RGB24 video and PCM16 audio with the reference VM. This check uses no input. The [game test](native/test_game.c) separately drives a full playthrough.

## What comes from DemoBench and what we added

| Upstream technology | DB32 Studio implementation |
|---|---|
| [Machine contract](https://github.com/janekm/demobench-agent-kit/blob/d70503df4478b030c61bf0d031b55afb99d84695/references/machine.md), [GPU](https://github.com/janekm/demobench-agent-kit/blob/d70503df4478b030c61bf0d031b55afb99d84695/references/gpu.md) and [SPU](https://github.com/janekm/demobench-agent-kit/blob/d70503df4478b030c61bf0d031b55afb99d84695/references/spu.md) | Our [C11 interpreter](native/db32.c) implements CPU execution, grouped compute, video scanout and audio scheduling. [Regression tests](native/check.mjs) compare pixels and samples against the kit’s WASM engine. |
| [Standard compression](https://github.com/janekm/demobench-agent-kit/blob/d70503df4478b030c61bf0d031b55afb99d84695/references/packing.md) and [experimental compression](https://github.com/janekm/demobench-agent-kit/blob/d70503df4478b030c61bf0d031b55afb99d84695/references/packing-research.md) | Our [MiniC compiler](minic/cc.mjs), [module expander](minic/library.mjs) and [kernel compiler](minic/compute.mjs) feed the upstream linker and packer. [Studio](studio/work.mjs) uses the experimental packer for Infinity Engine. DB32 permits a 4,096-byte payload. Studio counts the header toward the same limit. |
| [CUI](https://github.com/yappologistic/CUI/tree/5f1f2f0439cbe31f2b42175553859ded51610ac4) and [wgpu-native v29.0.1.1](https://github.com/gfx-rs/wgpu-native/releases/tag/v29.0.1.1) | The [editor](studio/main.c) uses CUI widgets and software rasterization. Our [WebGPU layer](studio/present.c) presents the BGRA canvas. Use `--software` for GDI presentation. The VM executes DB32 graphics instructions on the CPU. |
| [TinyCC](https://github.com/TinyCC/tinycc/tree/79ba990875c3c316f8cd06672896063e38f40887) and [Zig](https://ziglang.org/learn/overview/) | TinyCC builds the [Windows editor](studio/build.ps1). GCC builds the [real-time player and default batch renderer](native/build.ps1). Set `$env:DB32_TCC='1'` to switch the batch renderer to TinyCC. Cross-builds use TinyCC’s existing [ARM](https://github.com/TinyCC/tinycc/blob/79ba990875c3c316f8cd06672896063e38f40887/arm-gen.c), [ARM64](https://github.com/TinyCC/tinycc/blob/79ba990875c3c316f8cd06672896063e38f40887/arm64-gen.c) and [RISC-V](https://github.com/TinyCC/tinycc/blob/79ba990875c3c316f8cd06672896063e38f40887/riscv64-gen.c) backends. |
| [Windows waveOut](https://learn.microsoft.com/en-us/windows/win32/api/mmeapi/nf-mmeapi-waveoutwrite) and [Unicorn](https://www.unicorn-engine.org/) | The [game window](native/live.h) combines GDI display, queued audio and a 60 Hz loop. [Instruction-level tests](native/isa.py) call VM functions in Linux ELF binaries. |

### Real-time input extension

The [game library](minic/lib/game.h) supplies double buffering, palettes, clipped rectangles, 5×5 sprites and collision tests. [Game music](minic/lib/game_music.h) uses the DB32 SPU. See the [public C API](native/db32.h) for hosting.

After `db_load`, call `db_input(vm, mask, x, y)` on input changes and advance `db_frame` at 60 Hz. The host accumulates presses and releases between frames. Programs that never call `db_input` retain the original RAM behavior.

| RAM address | MiniC expression | Value |
|---|---|---|
| `0x2c000` | `load(pad, HELD)` | Currently held buttons |
| `0x2c004` | `load(pad, PRESSED)` | Buttons pressed since the last frame |
| `0x2c008` | `load(pad, RELEASED)` | Buttons released since the last frame |
| `0x2c00c` | `load(pad, POINTER)` | Low byte X, next byte Y, 65535 outside the screen |

The original WASM engine can verify output without input. Interactive play requires a host that implements this extension. The graphical editor and live player currently target Windows x86-64.

## Verification and portability

```powershell
node studio/work.mjs verify flux
.\native\test_game.exe
node native/check.mjs db32.exe --full

# Optional cross-build and emulation tests after the initial build
powershell -NoProfile -ExecutionPolicy Bypass -File .\dev.ps1 cross
py -3 -m pip install --target native/test-tools unicorn==2.1.4 pyelftools==0.33
py -3 native/isa.py --game
py -3 native/isa.py --game --tiny
```

The default regression checks 16 frames for each of nine demos, including RGB, PCM, dispatch counts and peak GPU ticks. The full run extends Lumen and Basalt to 528 frames each. Reports go to `artifacts/native/`. The Studio test intentionally triggers a syntax error and a 4,097-byte rejection to check rollback. Check the final PASS message and exit code.

Zig builds static Linux CLIs for x86-64, ARM32 hard-float, ARM64 and RISC-V 64. For the last three, a second build uses TinyCC for the VM object and Zig for the CLI and musl link. The emulator tests exercise VM functions and game state. They do not test OS startup, device drivers or physical hardware.

To render a previously built cartridge on Linux, run these commands from the repository root.

```sh
cc -std=c11 -O3 -ffp-contract=off -fno-fast-math native/db32.c native/cli.c -lm -o native/db32
./native/db32 minic/demos/flux/cart.db32 60 out.rgb out.wav
```

## Further reading and distribution

The detailed [Studio manual](studio/README.md), [MiniC guide](minic/README.md), [demo library guide](minic/DEMOS.md), [Sunspin notes](docs/SUNSPIN.md) and [Pelican Coast walkthrough](minic/COAST.md) are in Chinese. Studio previews the opening 512 frames of [Tidal Ark](minic/demos/ark/README.md) and [Infinity Engine](minic/demos/infinity/README.md). Full recording requires FFmpeg.

[Local media](docs/media/) includes the tour and ten clips for offline viewing. Generated cartridges, raw captures, dependencies, caches and bundles are excluded by [.gitignore](.gitignore). A development bundle can include local projects, third-party source and binaries. Review redistribution terms before sharing it. See `CUI/LICENSE`, `tinycc/COPYING`, `wgpu/LICENSE.MIT`, `wgpu/LICENSE.APACHE` and the [upstream kit](https://github.com/janekm/demobench-agent-kit).
