# 408 数据结构与算法（C11）

面向计算机考研 408 的学习工程：逐章手写 C 实现，通过示例、测试和理论题解加深理解。

## 开发环境

- Windows + VS Code
- GCC、GDB、GNU Make（Windows 命令为 `mingw32-make`）、GNU ar、Git
- C11；不依赖第三方 C 库

当前工作区配置使用 `D:/mingw64/bin`，换电脑时修改 `.vscode` 中的工具路径。

## 快速开始

在项目根目录的 PowerShell 中运行：

```powershell
mingw32-make
mingw32-make run MODULE=environment
mingw32-make test
```

VS Code：`Ctrl+Shift+B` 构建全部示例；`F5` 调试环境检查程序。其他模块可通过“运行任务”选择构建、运行或测试，并在调试下拉框选择“调试指定模块示例”。

```powershell
mingw32-make demo MODULE=seq_list
mingw32-make run MODULE=seq_list
mingw32-make test MODULE=seq_list
mingw32-make clean
```

`seq_list` 等学习模块需要先由学习者实现；当前只有 `environment` 环境检查可运行。Linux/macOS 使用 `make`，调试器路径需要自行调整。

## 目录

| 目录 | 用途 |
| --- | --- |
| `include/ds/` | 对外接口和结构定义 |
| `src/` | 算法实现，不含 `main()` |
| `examples/` | 各自包含 `main()` 的独立示例 |
| `tests/` | 各自包含 `main()` 的独立测试 |
| `exercises/` | 题目解法，暂不参与默认构建 |
| `docs/` | 理论、题解、错题、环境与学习进度 |
| `data/` | 示例输入 |
| `scripts/` | 构建辅助脚本 |
| `build/` | 自动生成的对象、静态库和可执行文件，不提交 |

构建系统扫描 `src/*.c`、`src/*/*.c`，示例与测试同样支持根目录及一层分类目录。示例命名为 `<module>_demo.c`，测试命名为 `test_<module>.c`，模块名须全项目唯一。实现编译为 `build/lib/libds.a`；示例与测试分别链接，避免多个 `main()` 冲突。

学习目录与预留实现见 [学习路线](docs/roadmap.md)；配置与验收见 [环境文档](docs/environment.md)。

## 协作方式

学习者提出问题、手敲代码并调试；AI 顾问提供理论解释、接口讨论、参考实现和调试建议。未经明确请求，AI 不批量完成算法模块。

## 许可证

原创代码采用 MIT 许可证。引用的题目、讲义和图片需单独标明来源与授权，不自动适用本项目许可证。
