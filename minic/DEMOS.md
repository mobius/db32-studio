# MiniC / DB32 视听项目

## 新建

工具需要 Node.js 22+。先按 [项目说明](../README.md) 恢复锁定的依赖。下列命令在 minic 目录中运行。

```powershell
node new.mjs aurora
node demo.mjs aurora
node demo.mjs aurora test
node demo.mjs aurora movie
```

四条命令分别创建、构建、验证和导出。每次验证都会重新构建。导出还需要 FFmpeg 和 libx264。新建命令拒绝覆盖已存在的目录。修改 demos/aurora 中的文件，输出为 cart.db32 和可粘贴进 viewer 的 cart.packed.asm。验证报告、PCM 录音和预览保存在 ../artifacts/aurora/。模板的音画周期是 512 帧。改名只需修改目录名，入口函数与目录名无关。

## 选择示例

- starter 最小视听模板。先在 scene.c 改颜色与频率，再在 notes.c 改乐谱。
- afterglow 分层山脊、程序化星空和透视网格。可参考 hash32 和 master 的用法。
- prism 四次旋转折叠与径向光环，展示复合表达式、局部循环和 256 帧快速节奏。
- orbit 最近球体求交和最多三次表面交互，展示 test_ball、normalize3 和 reflect3。地面阴影采用近似计算。

## 接口

- main.c 通过 #pragma db32 声明 GPU、SPU 和数据模块，再引入 lib/runtime.h。screen_start 接收图形入口和结束标签。需要只读模型时，额外调用 gpu_data(base, end)。soundtrack 接收音频入口和乐谱的两对标签。纯图形程序省略音频、乐谱声明和 soundtrack。纯音频程序只需调用 sound_only，随后可令 CPU 停机。
- draw_frame(mask) 使用视频计数器按位与 mask，时间传给 uniform(0)。present 交换 RGB888 双缓冲。周期 N 取 2 的幂，保持 demo.json 的 frames、viewport 的末参数、draw_frame 的 N-1 和 tempo(N×800, N×25) 一致。写入源码时用计算后的数值。
- lib/gpu/pixel.h 提供 viewport 和 output_rgb。RGB 需要三个连续 Lane。math.h 提供 sine、fract、absf、saturate、hash32，正弦参数单位为圈。scratch 与输入输出分开。rays.h 的 test_ball 比较命中距离并记录最近球心，传入的起点和方向各占连续三槽，球体占四槽。
- lib/audio/clock.h 在函数内声明合成器工作区，pluck.h 定义 tempo 和 pluck。先调用 tempo，再叠加声部，最后引入 stereo.h。pluck 参数依次为延迟步数、音轨字节偏移、泛音量、包络、左增益、右增益。32 个相位增量占前 128 字节，每个音轨 32 字节，休止符为 0。drums.h 和 master.h 分别提供打击乐与总增益。
- 编译器支持 Lane 引用参数、内联函数私有标签、浮点数组和带括号的浮点表达式。保留未声明的寄存器作临时槽，过深表达式会报错。最多 31 个可写槽。向量、绑定读写、类型转换和比较保持单独一行。int/float 形参采用只读文本替换。计算内核是专用 MiniC 方言。
- 框架默认 160×120、48 kHz 立体声、4 KiB 有效载荷。视频导出跳过前 16 帧，按虚拟时钟采集 N 帧，保留重复画面，不做补帧。movie 和 test 默认检查音频非静音，纯图形卡带可直接使用工具包验证。

## 回归

运行 node smoke.mjs 可重建四个示例，对照三个成品的验证卡带，并实测独立图形、独立音频和临时寄存器用尽的诊断。修改作品后先用 test 刷新相应报告。node build.mjs --test 检查 PelicanCoast 的原版哈希。node test.mjs 检查旧 CPU 前端。
