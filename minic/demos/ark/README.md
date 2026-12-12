# TIDAL ARK · 潮汐方舟

一艘双引擎领航舰从潮汐港起飞。飞行器沿海面追逐一颗带环行星，驶入由圆环收拢而成的方形航道。在轨道另一侧，星环掠过舰身，海平线重新出现。

作品由一张 DB32 卡带连续运行。画面、飞行路线、音乐和音色均由卡带生成。播放器、封装、视频章节和文件名位于卡带之外。

## 观看

视频版可直接打开 Tidal-Ark.mp4。离线放映包解压后，打开 index.html，点击画面播放或从右侧选择章节。Undertow.wav 是完整立体声音乐。视频分辨率 960×720，由 160×120 整数倍最近邻放大，60 Hz 扫描中会保留重复画面。视频没有插帧，计算机运行参考模拟器所花的时间长于片长。

## 构建

源码包只包含本作品及需要的 MiniC 模块。需要 Node.js 22+。若独立使用源码包，在解压后的根目录安装指定的引擎。已有 kit 的项目可跳过第一步。

```powershell
powershell -ExecutionPolicy Bypass -File .\dev.ps1 setup
node minic/demos/ark/build.mjs
node minic/demos/ark/build.mjs compact
node minic/demos/ark/build.mjs capture
```

第一条构建命令从 main.c 生成 cart.asm 和 cart.db32。compact 额外生成 LZ 区间编码版，逐字节核对解压后的 RAM 镜像并测试启动。capture 需要 FFmpeg 和 libx264，会连续录制全片并生成 MP4，约需数分钟和数百 MB 可写空间。运行卡带可用 `node kit/scripts/viewer.mjs`，将 cart.packed.asm 粘贴到本地 viewer，点击 Assemble & run 和 Sound on。

## 作品结构

- main.c 调度双缓冲和立体声输出，按 8192 个视频帧循环。屏幕更新受 GPU 计算用时和垂直同步控制。
- flight.c 用 17 行各 8 字节记录 16 段路线。最后一行重合于起点。每 512 帧切换一段，对滚转角、海平线、行星位置与尺度、隧道形状、色温和开口做平滑插值。
- scene.c 根据逐像素坐标计算天空、行星条带、星环前后遮挡、海面倒影和星芒。航道使用反距离投影与圆形和方形截面混合。领航舰通过对称的分段轮廓、斜面光照和衰减尾焰绘制。镜头里的空间感由解析投影和程序化图形共同实现。
- score.c 与 tide.c 构成《Undertow》。64 小节、112.5 BPM、512 个八分音符。以 36 个 32 位相位增量、和弦级数、两组旋律和力度表驱动低音、和弦、延迟声部、玻璃主音和鼓组。
- 两页 RGB888 起始于 0x10000 和 0x1e100，SPU 输出位于 0x2c200，程序解压到 0x2d000。两版解压后均为 7984 字节，RAM 镜像 SHA-256 为 042e227dbb9fe80bc360bcd5579b45ed942bf8fd7cf7b44c4e931639f5ffc44c。
- 录制版 DBLZ 使用 3668 字节压缩流加 308 字节解码器。紧凑版使用 3253 字节压缩流加 520 字节解码器。有效载荷不含 32 字节 DB32 文件头。两版启动耗时各约 27.75 和 73.61 虚拟毫秒。

## 参考验证

工具包默认验证器单次最多 3600 帧。capture.mjs 调用同一套 WASM 参考接口，一次启动跑完 8208 帧，逐帧排出 PCM，记录运行统计。跳过头 16 个预热帧后，从相同的时间点截取 8192 帧画面和 6553600 个立体声采样帧。film.mjs 恢复每幅画面保持的准确时长，在编码前再次核对整个 RGBA 序列的 SHA-256。主版的全部运行信息见 artifacts/ark/report.json。紧凑版单独验证 60 帧，记录见 artifacts/ark/check/compact/report.json。
