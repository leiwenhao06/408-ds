# 408 Data Structures and Algorithms (C++17)

A study project for the 408 computer science entrance exam. The learner types C++ implementations by hand and uses examples, tests, and written explanations to build understanding.

## Development Environment

- Windows and VS Code
- GCC, GDB, GNU Make (`mingw32-make` on Windows), GNU ar, and Git
- C++17 and the standard library only

The current workspace configuration uses tools under `D:/mingw64/bin`. Update the paths in `.vscode/` on another machine.

## Quick Start

Run these commands in PowerShell at the project root:

```powershell
mingw32-make
mingw32-make run MODULE=environment
mingw32-make test
```

In VS Code, press `Ctrl+Shift+B` to build all demos or `F5` to debug the environment demo. Use **Run Task** to build, run, or test another module, and select **Debug selected module demo** from the debug menu.

```powershell
mingw32-make demo MODULE=seq_list
mingw32-make run MODULE=seq_list
mingw32-make test MODULE=environment
mingw32-make clean
```

Nine linear-list, stack, and queue classes have implementations, demos, and module tests. Environment checks are included as well. On Linux or macOS, use `make` and adjust debugger paths.

## Layout

| Directory | Purpose |
| --- | --- |
| `include/ds/` | Public interfaces and data structure declarations |
| `src/` | Implementations without `main()` |
| `examples/` | Independent demos, each with its own `main()` |
| `tests/` | Independent tests, each with its own `main()` |
| `exercises/` | Problem solutions, excluded from the default build |
| `docs/` | Theory, solutions, review notes, and environment instructions |
| `data/` | Example inputs |
| `scripts/` | Build helper scripts |
| `build/` | Generated objects, static library, and executables; not committed |

The build scans `src/*.cpp` and `src/*/*.cpp`, as well as demos and tests in the root of their directories or one chapter subdirectory. Name demos `<module>_demo.cpp` and tests `test_<module>.cpp`. Module names must be unique across the project. Implementations are archived in `build/lib/libds.a`; demos and tests are linked separately so each can define `main()`.

See the [roadmap](docs/roadmap.md) for planned modules and the [environment guide](docs/environment.md) for setup and verification.

Code follows the [C++ Class Style](docs/conventions.md), with mechanical formatting rules in `.clang-format`. Class definitions remain visible in headers; storage members are private.

## Collaboration

The learner asks questions, types code, and debugs it. The AI advisor explains theory, discusses interfaces, and provides reference implementations in chat. Algorithm files are edited only when explicitly requested. All repository content uses English.

## License

Original code is licensed under MIT. Referenced problems, course material, and images need their own source and permission records; they are not automatically covered by this license.

See [From C to C++](docs/cpp_transition.md) for the API mapping, RAII, and copy policy.
