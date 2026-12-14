# Development Conventions

1. Define interfaces, index ranges, preconditions, and memory ownership first.
2. Declare interfaces in `include/ds/<chapter>/` and implement them in `src/<chapter>/`.
3. Add `examples/<chapter>/<module>_demo.cpp` and `tests/<chapter>/test_<module>.cpp`; each has its own `main()`.
4. Module names must be unique across the project. Use English for all paths, identifiers, comments, output strings, and documentation.
5. Use four spaces, UTF-8, and LF line endings. Use tabs for Makefile recipes.
6. Follow `docs/conventions.md` and `.clang-format` for C++ class naming, formatting, and API contracts.
7. Run `mingw32-make test MODULE=<module>` for normal and meaningful boundary cases.
8. Update documentation and the roadmap, then create a focused commit.

Suggested commit prefixes: `feat:`, `fix:`, `docs:`, `test:`, `build:`, and `chore:`.

Do not commit binaries, credentials, or copyrighted textbooks without permission. Tests must return a nonzero exit code on failure. Keep assertions enabled; do not add `-DNDEBUG` to the initial test setup.

The Makefile builds a static library. After deleting or renaming library sources, run `mingw32-make clean` before rebuilding to avoid stale archive members. Clean and rebuild after changing compiler options as well.
