# DB32 Demo 库

参考 [新建项目、示例与库接口](DEMOS.md)。

# PelicanCoast C 版

新版本入口为 [coast/main.c](coast/main.c)，运行 `node build.mjs` 构建。详见 [COAST.md](COAST.md)。下面保留旧版 CPU 示例说明。

# MiniC · DB32 CPU

使用 Node.js 22+，无需安装依赖。在本目录执行以下命令。工具包位于 ../kit，原版卡带位于 ../demo.db32。

```powershell
node cc.mjs main.c generated.asm kernels.asm
node ../kit/scripts/compress.mjs generated.asm -o generated.db32 --load 0x2d000
node ../kit/scripts/validate.mjs generated.db32 --frames 528 --out ../artifacts/minic-full
```

运行 `node test.mjs` 会执行 8 个 WASM 测试和 6 个错误诊断测试，然后重新编译示例并与原版逐字节比较。修改程序后若预期画面发生变化，使用上面的构建命令即可。

## 语言边界

- 入口为 int main(void)。外层函数体最多 10 个初始化的 int 局部变量，按声明顺序分配 r1 到 r10。r11 到 r14 用于中间结果，过深表达式会报错。return 把结果写入 r1 并停机。
- 有符号 32 位整数，十进制和十六进制字面量。支持赋值、括号、负号、加减乘、位运算 & | ^、移位、六种比较、if/else、while、do/while 和两种 C 注释。溢出回绕，右移保留符号。
- 内建 load(base, offset)、store(base, offset, value) 访问 32 位内存或设备寄存器。base 是局部变量，offset 是 4 的倍数且在有符号 16 位范围的字节偏移字面量。wfi() 等待设备事件。
- extern int 名称代表汇编标签地址，可对两个标签做差。kernels.asm 保留原 GPU、SPU 和数据，作为可选第三个文件参数追加。单独编译小程序可以省略此参数。
- 模块展开器支持引号路径 #include、整数 #define 和有限的 static inline void。store8 可写单字节。CPU 语言没有完整预处理器、通用函数调用、指针、数组、浮点、除法、标准库或完整 ISO C 语义。生成的 dynamic-1 汇编需由工具包链接打包。
