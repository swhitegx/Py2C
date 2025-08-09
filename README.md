# Python到C++编译器

一个将Python代码编译为C++代码的编译器项目，支持基本的Python语法特性。
注意：这个项目仍在早期测试阶段。

## 项目概述

这个编译器将Python源代码转换为等效的C++代码，然后编译并执行。它实现了完整的编译流程：词法分析、语法分析、语义分析和代码生成。

## 功能特性

- **词法分析**: 将Python源代码分解为标记(token)
- **语法分析**: 构建抽象语法树(AST)
- **语义分析**: 进行类型检查和符号表管理
- **代码生成**: 将AST转换为C++代码
- **运行时支持**: 提供Python内置函数的C++实现

## 项目结构

```
python_to_cpp_compiler/
├── lexer/                 # 词法分析器
│   ├── lexer.cpp
│   ├── lexer.h
│   └── token.h
├── parser/                # 语法分析器
│   ├── parser.cpp
│   ├── parser.h
│   └── ast.h
├── semantic_analyzer/     # 语义分析器
│   ├── semantic_analyzer.cpp
│   ├── semantic_analyzer.h
│   ├── symbol_table.cpp
│   └── symbol_table.h
├── code_generator/        # 代码生成器
│   ├── code_generator.cpp
│   └── code_generator.h
├── runtime/              # 运行时支持
│   ├── runtime.cpp
│   ├── runtime.h
│   ├── python_list.cpp
│   ├── python_list.h
│   ├── python_dict.cpp
│   ├── python_dict.h
│   ├── builtin_functions.cpp
│   └── builtin_functions.h
├── main.cpp              # 主程序入口
├── CMakeLists.txt        # CMake构建配置
├── Makefile              # Make构建配置
└── test.py              # 测试文件
```

## 构建要求

- **编译器**: 支持C++17的编译器 (GCC 7+, Clang 5+, MSVC 2017+)
- **构建工具**: CMake 3.10+ 或 Make
- **操作系统**: Linux, macOS, Windows

## 构建方法

### 使用CMake构建

```bash
# 创建构建目录
mkdir build
cd build

# 配置项目
cmake ..

# 编译项目
make
```

### 使用Make构建

```bash
# 直接编译
make
```

## 使用方法

编译完成后，可以使用以下命令编译Python文件：

```bash
# 编译Python文件为C++并执行
./python_to_cpp_compiler test.py
```

这个命令会：
1. 将`test.py`解析为AST
2. 生成对应的C++代码 (`test.py.cpp`)
3. 编译生成的C++代码
4. 执行编译后的程序

## 示例

### 输入Python代码 (test.py)
```python
def my_function(a, b):
    c = a + b
    return c

result = my_function(10, 20)
print(result)
```

### 生成的C++代码
编译器会生成等效的C++代码，包含必要的运行时支持。

### 输出
```
30
```

## 支持的Python特性

- 函数定义和调用
- 变量赋值和表达式
- 基本数据类型 (int, float, string)
- 列表和字典操作
- 基本的控制流结构

## 开发说明

### 添加新功能

1. **词法分析**: 在`lexer/`目录中添加新的标记类型
2. **语法分析**: 在`parser/`目录中扩展AST节点类型
3. **语义分析**: 在`semantic_analyzer/`目录中添加类型检查规则
4. **代码生成**: 在`code_generator/`目录中实现代码生成逻辑
5. **运行时**: 在`runtime/`目录中添加新的内置函数

### 调试

使用CMake的调试模式：
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

## 许可证

本项目采用MIT许可证。

## 贡献

欢迎提交Issue和Pull Request来改进这个项目。

## 联系方式

如有问题或建议，请通过GitHub Issues联系我们。 
