# Environment Setup and Verification

## Current Tools

The initial check found MinGW-w64 GCC 8.1.0, GDB 8.1, and GNU Make 4.2.1 targeting `x86_64-w64-mingw32`. The tool directory is `D:/mingw64/bin`. The project uses the existing installation and does not require CMake.

## VS Code

1. Open the project root as a folder.
2. Confirm that Microsoft's C/C++ extension is installed.
3. `.vscode/c_cpp_properties.json` sets GCC, C11, and the `include/` search path.
4. `.vscode/settings.json` overrides an incorrect global compiler path within this workspace.
5. Press `Ctrl+Shift+B` for `build-all`; use **Run Task** for module build, run, and test commands.
6. Open `examples/foundations/environment_demo.c`, set a breakpoint on a `printf` line, and press `F5`.
7. Inspect `status`, step through the code, and continue to normal exit.

The workspace provides a UTF-8 PowerShell terminal profile. New integrated terminals and VS Code task/debug terminals use code page 65001. An existing terminal retains its old code page; reopen it or run `chcp 65001` there.

`mingw32-make run MODULE=...` and the Make test targets also switch the current console to UTF-8 before running a program. If running an `.exe` directly, run `chcp 65001` first when its output contains UTF-8 text.

Use the project's `build-all`, `run-module`, and related tasks. The C/C++ extension's generated **build active file** task compiles only one `.c` file and cannot link this multi-file project. `build-all` should be the default task for `Ctrl+Shift+B`.

Debugging a selected module first builds all demos, then starts the chosen executable. A module without a demo cannot be debugged through that configuration. On another machine, adjust the absolute paths in `tasks.json`, `launch.json`, `c_cpp_properties.json`, and `settings.json`. Ensure the GCC and ar found on `PATH` belong to the same toolchain as GDB.

## Command-Line Verification

```powershell
gcc --version
gdb --version
mingw32-make --version
mingw32-make
mingw32-make run MODULE=environment
mingw32-make test
mingw32-make test MODULE=environment
```

The demo should print `408-ds: C11 build and run OK`, and the test should print `PASS: environment`. Both should exit with code 0.

To check a GDB breakpoint from PowerShell:

```powershell
@('break main', 'run', 'next', 'print status', 'continue') |
    Set-Content -LiteralPath build/gdb-check.gdb -Encoding ascii
gdb --batch -x build/gdb-check.gdb build/examples/environment_demo.exe
```

## Troubleshooting

- Header not found: confirm that the compiler path points to `gcc.exe` and that the project root is open in VS Code.
- Undefined reference: check that the implementation is under `src/` or one chapter subdirectory and that declarations match definitions.
- Multiple `main()` definitions: keep `main()` out of the library; link demos and tests separately.
- Command not found: put `D:\mingw64\bin` on `PATH`, then restart the terminal.
- Compiler options changed or sources renamed/removed: run `mingw32-make clean` before rebuilding.
- `No demo/test for MODULE=...`: the module is missing or its file name does not follow the convention.
- Assertions are part of the initial test setup; do not use `-DNDEBUG`.

Default compiler options include `-std=c11 -finput-charset=UTF-8 -fexec-charset=UTF-8 -Wall -Wextra -Wpedantic -g3 -O0`. The older Windows toolchain may not support the memory sanitizers used by newer toolchains.

Windows builds also define `__USE_MINGW_ANSI_STDIO=1` to support standard formatting, including `%zu` for `size_t`. IntelliSense uses the same definition.

GitHub Actions builds and tests on Linux; it does not replace local Windows GDB and VS Code debugging checks.

## Initial Verification Record (2026-12-02)

- A clean parallel build succeeded without compiler warnings.
- The environment demo ran successfully; the C standard value was 201112 and pointer size was 8 bytes.
- The full test target and the selected environment test passed.
- GDB stopped at `main`, stepped forward, read `status = DS_OK`, and exited normally.
- VS Code configuration files parsed as JSON; pressing F5 in the graphical interface was not verified at that time.
- This record verified the project environment, before any algorithm modules were implemented.
