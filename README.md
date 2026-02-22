# tinybfx 🪐

**25KB Brainfuck interpreter with REPL, file execution, and inline code**  
**25KB 的 Brainfuck 解释器，支持 REPL、文件运行和内联代码**

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
![Size](https://img.shields.io/badge/size-25KB-brightgreen)

---

## ✨ Features / 特性

- **25KB static binary** – runs everywhere / 静态编译，随处运行
- **REPL** – interactive mode with cell status / 交互模式，显示指针和当前值
- **File execution** – run `.bfx` files / 运行文件
- **Inline code** – `./tinybfx "++++++."` / 内联代码
- **Instruction repetition** – `+10` `>5` `-3` / 指令重复
- **Assignment sugar** – `=65` means `[-]+65` / 赋值语法糖
- **Comments** – `{...}` ignored / 注释支持
- **Ring tape** – 30000 cells with wrap-around / 环形纸带
- **Zero dependencies** – musl static link / 零依赖

---

## 📦 Quick Start / 快速开始

```bash
# Compile / 编译
musl-gcc -Os -s -static tinybfx.c -o tinybfx

# Optional: UPX compression (already 25KB) / UPX压缩（可选）
upx --best --lzma tinybfx -o tinybfx
```

---

## 🎮 Usage / 使用方法

### REPL mode / 交互模式
```bash
./tinybfx
# 00000 | 000 $ ++++++++
# 00000 | 008 $ .
```

### Inline code / 内联代码
```bash
./tinybfx "=72.=101.=108.=108.=111."  # Hello World
```

### Run file / 运行文件
```bash
./tinybfx hello.bfx
```

---

## 📁 Examples / 示例

```bf
=72.=101.=108.=108.=111.    { Hello World }
>10+20<5[-]                  { move 10, add 20, move back 5, clear cell }
>=48<=10[->.+<].             { print 0-9 }
```

---

## 🏗️ Build / 编译

```bash
git clone https://github.com/MrXie1109/tinybfx.git
cd tinybfx
musl-gcc -Os -s -static tinybfx.c -o tinybfx
```

Prerequisites / 依赖: `musl-gcc` (optional: `upx`)

---

## 📊 Size / 体积

| Component / 组件 | Size / 大小 |
|------------------|-------------|
| Core logic / 核心逻辑 | ~15KB |
| musl libc | ~8KB |
| UPX stub | ~2KB |
| **Total / 总计** | **25KB** |

*Smaller than your average meme image.*  
*比一张表情包还小。*

---

## 🔧 Technical / 技术细节

- **Language**: C99
- **Compiler**: musl-gcc (`-Os -s -static`)
- **Packer**: UPX `--best --lzma`
- **ELF**: Stripped, no section headers
- **Runtime**: No dynamic dependencies

---

## 📜 License / 许可证

MIT © 2026 MrXie1109

---

**Star if you like tiny things!** ⭐  
**喜欢小东西就点个Star吧！** ⭐
