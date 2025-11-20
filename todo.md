# Py2C Development To-Do List

This list tracks the remaining phases of the Py2C compiler development.

## Phase 2: 完善类型系统和类型转换机制 (Completed)
- [x] 修复 `std::bad_any_cast` 错误。
- [x] 完善 `to_string` 和 `to_bool` 对 `PythonList` 和 `PythonDict` 的支持。
- [x] 实现 `PythonList` 和 `PythonDict` 的 `len()` 方法。
- [x] 实现 `PythonList` 和 `PythonDict` 的比较运算符 (`==`, `!=`, `<`, `<=`, `>`, `>=`)。
- [ ] 完善 `type_system.cpp` 中 `promote_types` 对复杂类型的支持。
- [ ] 实现 `type_system.cpp` 中 `are_types_compatible` 对列表和字典的深度兼容性检查。

## Phase 3: 创建和完善项目文档 (Current)
- [x] 创建 `README.md`。
- [x] 创建 `todo.md`。

## Phase 4: 准备和交付 Alpha 版本
- [ ] 确保所有核心功能（加法、len、比较）通过测试。
- [ ] 打包编译器和运行时库。
- [ ] 推送到 GitHub。

## Phase 5: 扩展Python语法支持
- [ ] 实现更多的内置函数（e.g., `range`, `min`, `max`, `sum`）。
- [ ] 实现控制流语句（`if/else`, `for`, `while`）。
- [ ] 实现函数定义和调用（包括默认参数和关键字参数）。
- [ ] 实现类和对象（基本面向对象）。

## Phase 6: 实现模块导入机制
- [ ] 实现 `import` 语句的解析和处理。
- [ ] 实现模块的运行时加载机制。

## Phase 7: 添加外部库绑定支持
- [ ] 研究如何绑定 C++ 库到 Python 运行时。
- [ ] 实现一个简单的外部库绑定示例（e.g., `math` 模块）。

## Phase 8: 测试和验证编译器功能
- [ ] 编写更全面的单元测试。
- [ ] 编写集成测试，测试编译后的 Python 代码。

## Phase 9: 打包和交付完整的编译器
- [ ] 最终代码清理和优化。
- [ ] 生成最终版本。
- [ ] 推送到 GitHub。
