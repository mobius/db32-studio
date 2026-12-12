# SUNSPIN · 鹈鹕的海岸骑行

此页记录原始汇编版。以下命令从项目根目录执行，先按 [开发环境说明](../README.md) 恢复依赖。Sunspin.mp4 需自行导出。它取自 DB32 参考引擎的第 17 到 528 帧，按原始时间播放，画面从 160×120 做最近邻放大，音乐取自同一版卡带的验证录音。

## 运行与构建

在本目录打开 PowerShell，使用 Node.js 22 或更新版本。

```powershell
$env:DEMO_BENCH = (Resolve-Path kit).Path
node kit/scripts/compress.mjs demo.asm -o demo.db32 --load 0x2d000
node kit/scripts/validate.mjs demo.db32 --frames 528 --out artifacts/final
node kit/scripts/viewer.mjs
```

打开 http://localhost:4173 并粘贴 demo.packed.asm，选择 Assemble & run 和 Sound on。demo.asm 是压缩前的可编辑源文件。重新导出视频时，先完成验证，再使用已安装的 FFmpeg 运行 `node movie.mjs`。

## 实现

- CPU 负责 RGB888 双缓冲和设备调度。两页起始地址为 0x10000 和 0x1e100，音频缓冲在 0x2c200，解压后的程序在 0x2d000。
- GPU 以正交相机发射主射线，按高度剔除物体，把射线变换到剪切椭球的局部坐标系，求最近交点并计算明暗。轮圈和曲柄使用平面求交，海岸背景使用分层程序绘制。没有递归反射或路径追踪。
- SPU 逐样本计算抛物线振荡器、泛音、包络、延迟声部、扫频底鼓和噪声打击乐。每八分音符 12,800 个采样，32 步为一轮。音频与相机周期均为 512 个虚拟视频帧。
- 参考验证结果见 artifacts/final/report.json。启动解压期间的第 2 帧为黑屏。528 个虚拟帧内完成 175 次 GPU 调度，约每秒虚拟时间 20 幅新画面。此机 WASM 验证耗时约 61 秒。
