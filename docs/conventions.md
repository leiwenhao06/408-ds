# Modern C Library Style

This project uses a small C11 library style adapted for learning data structures. Public structure layouts stay visible so the learner can inspect invariants and memory layout. The repository's `.clang-format` is the formatting authority.

## Naming and Formatting

- Use four spaces, Allman braces, `Type *pointer`, a 100-column target, and one declaration per line where practical.
- Use `snake_case` for files and functions, `PascalCase` for types, and uppercase names for macros and enum constants.
- Prefix every public function with its module name. Keep implementation-only helpers `static`.
- Put standard-library includes before project headers in demos; implementation files include their own header first.
- Use English for comments, output strings, documentation, and configuration labels.

## Interfaces and Ownership

- Use C11. Start with `int` elements in basic modules to keep the data structures easy to study.
- Use zero-based indexes in project interfaces. Explain any conversion from a textbook's one-based positions.
- Use `size_t` for lengths and capacities; avoid unsigned underflow in reverse loops.
- Return `DsStatus` for failures and use output parameters for data. Do not reserve a valid element value such as `-1` as an error marker.
- Use `const` where possible for read-only operations and document whether null pointers are allowed.
- Pair allocation with deallocation. State whether the caller or container owns data, and keep structures valid after failures.
- Document initialization and destruction behavior; do not destroy an uninitialized object.
- Do not put `main()` in `src/`. Basic operations should not perform interactive input.
- Use include guards in headers and avoid defining mutable global objects there.
- State input size, best/average/worst cases, and whether recursion stack is included when discussing complexity.

When a problem requires different conventions, follow the problem and explain the difference from the project interface.
