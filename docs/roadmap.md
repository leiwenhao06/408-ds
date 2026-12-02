# 学习路线与实现清单

建议顺序：C 基础与复杂度 → 线性表 → 栈、队列 → 数组、串 → 树 → 图 → 查找 → 排序。

- [x] 工程骨架、构建与调试配置、环境检查程序
- [ ] C 指针、递归、结构体、动态内存、渐进复杂度
- [ ] 线性表：seq_list、singly_linked_list、doubly_linked_list、circular_list、static_linked_list
- [ ] 栈：array_stack、linked_stack、shared_stack；括号匹配与表达式求值
- [ ] 队列：circular_queue、linked_queue、deque
- [ ] 数组：matrix、packed_matrix、sparse_matrix；特殊矩阵压缩存储与下标映射
- [ ] 串：seq_string、heap_string、pattern_match（朴素匹配、KMP）
- [ ] 树：binary_tree、threaded_binary_tree、general_tree、huffman_tree、disjoint_set
- [ ] 图：adjacency_matrix、adjacency_list、traversal（DFS/BFS）、mst（Prim/Kruskal）、shortest_path（Dijkstra/Floyd）、dag（拓扑排序/关键路径）
- [ ] 查找：sequential_search、binary_search、indexed_search、bst、avl、hash_chaining、hash_open_addressing
- [ ] 查找进阶：b_tree、b_plus_tree；红黑树原理与操作分析
- [ ] 排序：insertion_sort、shell_sort、bubble_sort、quick_sort、selection_sort、heap_sort、merge_sort、radix_sort
- [ ] 外部排序专题：多路归并、败者树、置换选择
- [ ] 综合练习与真题复盘

每个模块完成标准：理解原理 → 手写接口与实现 → 运行示例 → 边界测试 → 写出复杂度和易错点 → 独立复现。

上述名称是未来文件的命名约定，不代表已经存在相应实现。按需创建 `.h` / `.c`，不添加没有内容的源码文件。考试范围以后续正式大纲为准。
