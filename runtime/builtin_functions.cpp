#include "builtin_functions.h"
#include "type_system.h"
#include "python_list.h"
#include "python_dict.h"
#include <iostream>
#include <sstream>
#include <cmath>

namespace python_runtime {

    // Helper to perform arithmetic operation on two numeric std::any objects
    template<typename Op>
    std::any numeric_op(const std::any& left, const std::any& right, Op op) {
        if (!is_numeric(left) || !is_numeric(right)) {
            throw std::runtime_error("Unsupported types for arithmetic operation");
        }

        std::any promoted = promote_types(left, right);
        PythonType promoted_type = get_python_type(promoted);

        if (promoted_type == PythonType::INT) {
            int l = std::any_cast<int>(to_int(left));
            int r = std::any_cast<int>(to_int(right));
            return op(l, r);
        } else if (promoted_type == PythonType::FLOAT) {
            double l = std::any_cast<double>(to_float(left));
            double r = std::any_cast<double>(to_float(right));
            return op(l, r);
        }
        throw std::runtime_error("Internal error in numeric_op");
    }

    // Arithmetic operations
    std::any add(const std::any& left, const std::any& right) {
        if (are_types_compatible(left, right, "add")) {
            PythonType left_type = get_python_type(left);
            PythonType right_type = get_python_type(right);

            if (left_type == PythonType::STRING && right_type == PythonType::STRING) {
                return std::any_cast<std::string>(to_string(left)) + std::any_cast<std::string>(to_string(right));
            } else if (is_numeric(left) && is_numeric(right)) {
                return numeric_op(left, right, [](auto l, auto r) { return l + r; });
            }
        }
        throw std::runtime_error("Unsupported types for addition: " + get_type_info(left).name + " and " + get_type_info(right).name);
    }

    std::any subtract(const std::any& left, const std::any& right) {
        if (is_numeric(left) && is_numeric(right)) {
            return numeric_op(left, right, [](auto l, auto r) { return l - r; });
        }
        throw std::runtime_error("Unsupported types for subtraction");
    }

    std::any multiply(const std::any& left, const std::any& right) {
        if (is_numeric(left) && is_numeric(right)) {
            return numeric_op(left, right, [](auto l, auto r) { return l * r; });
        }
        throw std::runtime_error("Unsupported types for multiplication");
    }

    std::any divide(const std::any& left, const std::any& right) {
        if (is_numeric(left) && is_numeric(right)) {
            // Python division is float division unless both are integers and it's floor division
            // For simplicity, we'll implement true division (float result)
            double l = std::any_cast<double>(to_float(left));
            double r = std::any_cast<double>(to_float(right));
            if (r == 0.0) {
                throw std::runtime_error("division by zero");
            }
            return l / r;
        }
        throw std::runtime_error("Unsupported types for division");
    }

    std::any modulo(const std::any& left, const std::any& right) {
        if (is_numeric(left) && is_numeric(right)) {
            // Python modulo is complex for floats, we'll stick to integer modulo for now
            if (get_python_type(left) == PythonType::INT && get_python_type(right) == PythonType::INT) {
                int l = std::any_cast<int>(to_int(left));
                int r = std::any_cast<int>(to_int(right));
                if (r == 0) {
                    throw std::runtime_error("integer modulo by zero");
                }
                return l % r;
            }
        }
        throw std::runtime_error("Unsupported types for modulo");
    }

    // Helper to perform comparison operation on two std::any objects
    template<typename Op>
    std::any compare_op(const std::any& left, const std::any& right, Op op) {
        if (!are_types_compatible(left, right, "compare")) {
            throw std::runtime_error("Unsupported types for comparison");
        }

        PythonType left_type = get_python_type(left);
        PythonType right_type = get_python_type(right);

        if (is_numeric(left) && is_numeric(right)) {
            std::any promoted = promote_types(left, right);
            PythonType promoted_type = get_python_type(promoted);

            if (promoted_type == PythonType::INT) {
                int l = std::any_cast<int>(to_int(left));
                int r = std::any_cast<int>(to_int(right));
                return op(l, r);
            } else if (promoted_type == PythonType::FLOAT) {
                double l = std::any_cast<double>(to_float(left));
                double r = std::any_cast<double>(to_float(right));
                return op(l, r);
            }
        } else if (left_type == PythonType::STRING && right_type == PythonType::STRING) {
            std::string l = std::any_cast<std::string>(left);
            std::string r = std::any_cast<std::string>(right);
            return op(l, r);
        }
        
        // Fallback for non-numeric, same-type comparison (e.g., list, dict)
        // This is a placeholder and needs proper implementation for complex types
        if (left_type == right_type) {
            // For now, we'll just return false for non-implemented types
            return false;
        }

        throw std::runtime_error("Internal error in compare_op");
    }

    // Comparison operations
    std::any compare_eq(const std::any& left, const std::any& right) {
        // Python's equality comparison is more lenient than C++'s
        // For now, we'll use the compare_op helper which handles numeric and string
        try {
            return compare_op(left, right, [](auto l, auto r) { return l == r; });
        } catch (const std::runtime_error&) {
            // If compare_op fails, it means the types are not compatible for
            // the simplified comparison. Python's `==` works for all types.
            // For now, we'll return false if types are completely different.
            return get_python_type(left) == get_python_type(right);
        }
    }

    std::any compare_ne(const std::any& left, const std::any& right) {
        try {
            return compare_op(left, right, [](auto l, auto r) { return l != r; });
        } catch (const std::runtime_error&) {
            return get_python_type(left) != get_python_type(right);
        }
    }

    std::any compare_lt(const std::any& left, const std::any& right) {
        return compare_op(left, right, [](auto l, auto r) { return l < r; });
    }

    std::any compare_le(const std::any& left, const std::any& right) {
        return compare_op(left, right, [](auto l, auto r) { return l <= r; });
    }

    std::any compare_gt(const std::any& left, const std::any& right) {
        return compare_op(left, right, [](auto l, auto r) { return l > r; });
    }

    std::any compare_ge(const std::any& left, const std::any& right) {
        return compare_op(left, right, [](auto l, auto r) { return l >= r; });
    }

    // Built-in functions
    std::any print(const std::vector<std::any>& args) {
        for (size_t i = 0; i < args.size(); ++i) {
            std::cout << std::any_cast<std::string>(to_string(args[i]));
            if (i < args.size() - 1) {
                std::cout << " ";
            }
        }
        std::cout << std::endl;
        return std::any(); // None
    }

    std::any len(const std::any& obj) {
        PythonType type = get_python_type(obj);
        if (type == PythonType::STRING) {
            return (int)std::any_cast<std::string>(obj).length();
        } else if (type == PythonType::LIST) {
            return (int)std::any_cast<PythonList>(obj).len();
        } else if (type == PythonType::DICT) {
            return (int)std::any_cast<PythonDict>(obj).len();
        }
        throw std::runtime_error("object of type '" + get_type_info(obj).name + "' has no len()");
    }

    std::any type(const std::any& obj) {
        return get_type_info(obj).name;
    }

    std::any str(const std::any& obj) {
        return to_string(obj);
    }

    std::any int_func(const std::any& obj) {
        return to_int(obj);
    }

    std::any float_func(const std::any& obj) {
        return to_float(obj);
    }

    std::any bool_func(const std::any& obj) {
        return to_bool(obj);
    }

}
