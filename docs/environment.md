# Environment Setup and Verification

The project uses the existing MinGW-w64 GCC/G++ 8.1.0, GDB, GNU Make, and ar under `D:/mingw64/bin`. No software installation is required. C++17 is selected with `-std=c++17`; use g++ for compiling and linking.

## VS Code

Open the project root. The C/C++ extension reads `.vscode/c_cpp_properties.json`, which selects `g++.exe`, C++17, and `include/`. Workspace settings use the same compiler. Press Ctrl+Shift+B to build all demos, or F5 to debug the environment demo. Choose the selected-module launch configuration to debug another module. Use the provided Make tasks rather than a single-active-file build, because modules link against the project library.

Files use UTF-8 and LF. New integrated PowerShell terminals and Make run/test commands select code page 65001. All program output is English.

## Commands

```powershell
g++ --version
mingw32-make
mingw32-make run MODULE=linked_deque
mingw32-make test
mingw32-make test MODULE=linked_deque
```

The environment demo reports `C++17 build and run OK` and a C++ standard value of at least 201703. All test programs return zero on success. The compiler enables `-Wall -Wextra -Wpedantic`; assertions must remain enabled.

After switching from C or changing compiler options, run `mingw32-make clean` once to remove stale objects, archive members, and dependency files. The checked clean script only removes the project's generated build directory.

For header errors, check the include search path. For undefined references, ensure the `.cpp` file is under `src/` or one chapter subdirectory. Do not put `main()` in the library. On another machine, update `.vscode/` tool paths and use matching compiler/debugger tools. Linux uses `make`; GitHub Actions builds and runs the tests there.

The older MinGW installation may not support memory sanitizers. Passing functional tests does not constitute a sanitizer or leak-check result. VS Code graphical F5 behavior should be checked locally after reloading the workspace.
