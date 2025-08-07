#ifndef BUILTIN_FUNCTIONS_H
#define BUILTIN_FUNCTIONS_H

#include <any>
#include "python_list.h"
#include "python_dict.h"

namespace python_runtime {

    // Built-in function: len()
    std::any len(const std::any& obj);

    // Built-in function: str()
    std::any str(const std::any& obj);

    // Built-in function: int()
    std::any int_func(const std::any& obj);

    // Built-in function: float()
    std::any float_func(const std::any& obj);

    // Built-in function: bool()
    std::any bool_func(const std::any& obj);

    // Built-in function: type()
    std::any type(const std::any& obj);

    // Built-in function: range() - simplified version
    PythonList range(int start, int stop = -1, int step = 1);

    // Arithmetic operations
    std::any add(const std::any& left, const std::any& right);
    std::any subtract(const std::any& left, const std::any& right);
    std::any multiply(const std::any& left, const std::any& right);
    std::any divide(const std::any& left, const std::any& right);
    std::any modulo(const std::any& left, const std::any& right);

    // Comparison operations
    std::any compare_eq(const std::any& left, const std::any& right);
    std::any compare_ne(const std::any& left, const std::any& right);
    std::any compare_lt(const std::any& left, const std::any& right);
    std::any compare_le(const std::any& left, const std::any& right);
    std::any compare_gt(const std::any& left, const std::any& right);
    std::any compare_ge(const std::any& left, const std::any& right);

    // Logical operations
    std::any logical_and(const std::any& left, const std::any& right);
    std::any logical_or(const std::any& left, const std::any& right);
    std::any logical_not(const std::any& val);

    // Unary operations
    std::any negate(const std::any& val);

}

#endif // BUILTIN_FUNCTIONS_H


