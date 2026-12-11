# Roadmap and Implementation Checklist

Suggested order: C fundamentals and complexity, linear lists, stacks and queues, arrays and strings, trees, graphs, searching, and sorting.

- [x] Project layout, build and debug configuration, and environment demo
- [ ] C pointers, recursion, structures, dynamic memory, and asymptotic complexity
- [ ] Linear lists: `seq_list`, `singly_linked_list`, `doubly_linked_list`, `circular_list`, `static_linked_list`
- [ ] Stacks: `array_stack`, `linked_stack`, `shared_stack`; bracket matching and expression evaluation
- [ ] Queues: `circular_queue`, `linked_queue`, `deque`
- [ ] Arrays: `matrix`, `packed_matrix`, `sparse_matrix`; compressed storage and index mapping
- [ ] Strings: `seq_string`, `heap_string`, `pattern_match` (naive matching and KMP)
- [ ] Trees: `binary_tree`, `threaded_binary_tree`, `general_tree`, `huffman_tree`, `disjoint_set`
- [ ] Graphs: `adjacency_matrix`, `adjacency_list`, traversal (DFS/BFS), MST (Prim/Kruskal), shortest paths (Dijkstra/Floyd), DAG algorithms (topological sort and critical path)
- [ ] Searching: `sequential_search`, `binary_search`, `indexed_search`, `bst`, `avl`, `hash_chaining`, `hash_open_addressing`
- [ ] Advanced searching: `b_tree`, `b_plus_tree`; red-black tree principles
- [ ] Sorting: `insertion_sort`, `shell_sort`, `bubble_sort`, `quick_sort`, `selection_sort`, `heap_sort`, `merge_sort`, `radix_sort`
- [ ] External sorting: multiway merge, loser tree, and replacement selection
- [ ] Integrated exercises and past-paper review

A module is complete when the learner understands it, types the interface and implementation, runs the demo, covers meaningful edge cases, explains complexity and pitfalls, and reproduces it independently.

Existing linear-list and stack source files are not marked complete because their module tests and chapter notes are still pending. Planned names do not imply that files already exist. Create `.h` and `.c` files as needed, and use the official syllabus for the exam year to confirm scope.
