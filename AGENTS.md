# Collaboration Rules

- This project helps the learner type and debug C data structures and algorithms by hand.
- By default, explain theory, discuss interfaces, and provide reference code in chat. Edit algorithm files only when explicitly asked.
- Infrastructure, environment repairs, and explicitly authorized project configuration may be implemented directly.
- Do not install software. Explain the reason and installation plan if a new tool is needed.
- Use C11 and the standard library only. Prefix module functions; do not put `main()` in `src/`.
- Follow the Modern C Library Style defined in `docs/conventions.md` and `.clang-format`. Keep structure layouts public for learning unless the user requests an opaque API.
- Use English for all repository content, including code comments, output strings, documentation, configuration labels, and future reference code.
- Follow `CONTRIBUTING.md` and `docs/conventions.md`; maintain relevant documentation and meaningful tests.
- Do not label a problem as an official exam question without a source, or mark an unimplemented module as complete.
- Before committing, run checks appropriate to the change. Do not commit `build/` or credentials.
- Do not force-push or overwrite the learner's code or commit history.
