# C++ Class Style

Use C++17 and the standard library only. Keep Allman braces, four spaces, `Type *pointer`, `Type &reference`, and a 100-column target. `.clang-format` is authoritative. Use English for repository text, comments, and output.

## Naming and Encapsulation

- Use `.hpp` headers and `.cpp` implementation files with include guards.
- Put project types in namespace `ds`. Use PascalCase class names, snake_case methods, uppercase enum values and constants, and a trailing underscore for private data members.
- Keep class definitions visible in headers for study. Store representation and node types under `private`; expose operations under `public`.
- Use `int` elements initially. Implement the underlying array and links by hand; standard containers can serve as independent test oracles.
- Keep `main()` in examples and tests. Basic operations do not print or read interactive input.

## Lifetime and Ownership

- Constructors establish empty, valid objects. Destructors release owned nodes automatically (RAII).
- `clear()` releases elements and leaves the object reusable. Callers do not call destructors directly.
- Linked containers own their raw node pointers and pair `new (std::nothrow)` with `delete`. Manual links are intentional for learning; ownership stays inside the class.
- Linked containers explicitly delete copying and moving. Embedded sentinels and owned nodes make generated shallow copies unsafe. Deep copying and sentinel-aware moves are future exercises.
- Array containers have safe default value copying. Their fixed capacity is `static constexpr`.
- Use iterative cleanup to avoid recursion depth proportional to list length.

## Contracts

- Use zero-based indexes; insertion permits `index == size()`, other indexed operations require `index < size()`.
- Return scoped `Status` values. Preserve the existing status/output-parameter approach to make the C-to-C++ transition easy to compare.
- Removal output pointers default to `nullptr` to discard a value. `get`, `find`, and `peek` require non-null output pointers. Failures leave the container and output unchanged.
- `size()` and `empty()` are read-only queries. SharedStack also exposes `left_size()` and `right_size()`.
- Read-only operations are `const`; operations that cannot throw are `noexcept`. Allocation failure returns `Status::ALLOC`.
- State complexity in terms of element count, including traversal before insertion or deletion. The linked-list display demos use repeated indexing and therefore take O(n^2); they are not traversal algorithm benchmarks.

## Verification

Run `mingw32-make` and `mingw32-make test`. Tests cover boundaries, fixed capacities, clear/reuse, copy policy, and deterministic operation sequences compared with standard containers. Do not disable assertions. Allocation failure branches are not deterministically injected by the current tests.
