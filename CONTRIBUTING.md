# 开发约定

1. 先明确接口、下标范围、前置条件和内存所有权。
2. 在 `include/ds/<chapter>/` 声明，在 `src/<chapter>/` 实现。
3. 添加 `examples/<chapter>/<module>_demo.c` 与 `tests/<chapter>/test_<module>.c`；每个文件各有一个 `main()`。
4. 模块名全项目唯一；路径、文件和标识符采用英文，解释文档采用中文。
5. 使用 4 空格、UTF-8、LF；Makefile 配方使用 Tab。
6. 用 `mingw32-make test MODULE=<module>` 验证正常情况和有意义的边界情况。
7. 更新文档和学习路线，再创建粒度清晰的提交。

建议提交前缀：`feat:` 新模块，`fix:` 修复，`docs:` 文档，`test:` 测试，`build:` 构建，`chore:` 工程维护。

不要提交二进制产物、个人凭据、未获许可的整本教材。测试失败应返回非零退出码。初期使用 `assert` 的测试必须保留断言，不添加 `-DNDEBUG`。

Makefile 使用静态库。删除或重命名库源码后先执行 `mingw32-make clean` 再重建，避免旧归档成员残留；更改编译选项后也应清理重建。
