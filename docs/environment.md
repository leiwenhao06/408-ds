# 环境配置与验收

## 当前工具

初始检测：MinGW-w64 GCC 8.1.0、GDB 8.1、GNU Make 4.2.1，目标平台为 x86_64-w64-mingw32。工具目录为 `D:/mingw64/bin`。沿用现有安装，不需要 CMake。

## VS Code

1. 通过“打开文件夹”打开项目根目录。
2. 确认已安装 Microsoft C/C++ 扩展。
3. `.vscode/c_cpp_properties.json` 指定 GCC、C11、`include/` 搜索目录。
4. `.vscode/settings.json` 在工作区覆盖错误的全局编译器路径，不修改用户全局设置。
5. `Ctrl+Shift+B` 执行 `build-all`；“运行任务”提供模块构建、运行、测试。
6. 打开 `examples/foundations/environment_demo.c`，在 `printf` 行设置断点，按 F5，选择环境检查程序。
7. 查看 `status`，单步执行，再继续到正常退出。

指定模块调试会先构建全部示例，然后启动所选模块。尚未实现的模块没有可执行文件，不能直接调试。

换电脑时修改 `tasks.json`、`launch.json`、`c_cpp_properties.json` 与 `settings.json` 中的绝对路径。构建命令中的 GCC/ar 通过 PATH 查找，确保与调试器属于同一套工具链。

## 命令行验收

```powershell
gcc --version
gdb --version
mingw32-make --version
mingw32-make
mingw32-make run MODULE=environment
mingw32-make test
mingw32-make test MODULE=environment
```

示例应输出 `408-ds: C11 build and run OK`，测试应输出 `PASS: environment`，并返回退出码 0。

命令行验证断点：

```powershell
@('break main', 'run', 'next', 'print status', 'continue') |
    Set-Content -LiteralPath build/gdb-check.gdb -Encoding ascii
gdb --batch -x build/gdb-check.gdb build/examples/environment_demo.exe
```

## 常见问题

- 头文件标红：检查编译器路径是否为 `gcc.exe`，并确认从项目根目录打开。
- 未定义引用：确认实现位于 `src/` 或它的一层子目录，且函数声明与定义一致。
- 多个 `main()`：库实现不能含 `main()`；示例和测试分别链接。
- 找不到命令：确保 `D:\mingw64\bin` 在 PATH，修改后重启终端。
- 修改编译选项或删除/重命名源码后：先 `mingw32-make clean` 再构建。
- `No demo/test for MODULE=...`：模块尚未实现或命名不符合约定。
- 测试依赖断言，不使用 `-DNDEBUG`。

默认编译选项为 `-std=c11 -Wall -Wextra -Wpedantic -g3 -O0`。目前没有开启该旧版 Windows 工具链可能不支持的内存消毒器。

Windows 构建额外定义 `__USE_MINGW_ANSI_STDIO=1`，启用 MinGW 的标准格式化支持（包括打印 `size_t` 的 `%zu`）。IntelliSense 使用相同宏。

GitHub Actions 配置用于 Linux 上的构建与测试；它不能替代本地 Windows 的 GDB 与 VS Code 调试验收。

## 初次验收记录（2026-12-02）

- 清理后并行构建成功，未产生编译警告。
- 环境示例正常运行；C 标准值为 201112，指针大小为 8 字节。
- 全部测试与指定模块测试均通过。
- GDB 成功命中 `main`，单步后读取 `status = DS_OK`，程序正常退出。
- VS Code 配置文件通过 JSON 解析检查；尚未通过 VS Code 图形界面实际按 F5 验证。
- 算法模块尚未实现，因此以上仅代表工程环境验收。
