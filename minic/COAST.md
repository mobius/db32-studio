# PelicanCoast · MiniC-DB32

在 minic 目录打开 PowerShell。需要 Node.js 22+ 和同级的 demo-bench 工具包。请按 [项目说明](../README.md) 恢复锁定的依赖。只生成汇编时无需工具包。

```powershell
node cc.mjs coast/main.c coast/coast.asm
node build.mjs
node build.mjs --test
node build.mjs --validate
```

第一条命令只生成汇编。第二条从头编译并打包，生成 coast/coast.db32 和可粘贴到 viewer 的 coast/coast.packed.asm。第三条对原版做回归测试，主动修改作品后预期哈希会变化。第四条从头构建并在 WASM 参考引擎中运行 528 帧，结果位于 ../artifacts/coast-c。

## 改作品时从哪里开始

| 文件 | 用途 |
|---|---|
| coast/main.c | CPU 入口，按顺序初始化设备、启动音乐、逐帧绘制和翻页 |
| coast/scene.h、song.h | 声明公共标签并链接计算程序和数据 |
| lib/devices.h、render.h、display.h、sound.h | 设备地址、GPU 调度、双缓冲及 SPU 配置 |
| coast/renderer.c | 镜头、脚踏和角色运动。第一处 wave 的第四个参数控制镜头偏转 |
| coast/stages | 相机振荡器、轮圈、椭球求交、海岸和着色阶段 |
| coast/model.c | Ball 的八个值依次为中心 xyz、三个半轴、水平剪切、RGB。保留分组名称和顺序，改变高度时同步检查 intersect.h 的剔除范围 |
| coast/synth.c | 六个 pluck 声部，依次设置延迟步数、轨道字节偏移、泛音量、包络、左右电平 |
| lib/audio | 拨弦合成、底鼓及噪声打击乐 |
| coast/score.c | 32 个相位增量，后接低音、和弦和旋律各 32 步。索引 0 为休止，索引范围 0 到 31 |

## 库约定

这是针对 DB32 的 MiniC 方言，需要这里的编译器。CPU 支持双引号 include、全局寄存器变量、static inline void 函数和 extern int 标签。头文件按绝对路径去重。内联参数按名字替换，只使用简单只读值，不要递归。保持 main.c 的初始化次序，gpu_init 和 gpu_data 设置显示和音频共用的 rw 与 one。静音版可一起去掉 song.h、sound.h 和 audio_init、audio_data、audio_play。

编译器按 #pragma db32 gpu、spu、data 的出现顺序链接 .c 文件。计算模块导出函数名和附加 End 的结束标签，数据模块导出每个数组名和首数组名附加 End 的结束标签。所有标签共享命名空间。

计算程序每行一条语句，浮点表达式可嵌套。Lane 表示 32 位槽，.f、.i、.u 分别按浮点、有符号、无符号访问同一组位。zero 恒为零，其他槽按声明顺序对应 g1 到 g31。向量内建从指定槽开始读取或写入三个连续槽，球体参数占四个槽，调整声明顺序时需同时维护布局。条件跳转用 if 和 goto。Ball、Lane、hit_sphere、uniform、read_word 等是编译器内建。GPU 和 SPU 的阶段头文件共享所属内核的槽和标签，不能作为独立的通用 C 函数编译。

构建不依赖原始 demo.asm、kernels.asm 或旧卡带。项目中 minic 根目录的 main.c 与 kernels.asm 保留为旧版 CPU 编译示例。
