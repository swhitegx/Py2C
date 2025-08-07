#include "builtin_functions.h"
#include "runtime.h"
#include <stdexcept>

namespace python_runtime {

    // Built-in function: len()
    std::any len(const std::any& obj) {
        if (obj.type() == typeid(PythonList)) {
            return static_cast<int>(std::any_cast<PythonList>(obj).len());
        } else if (obj.type() == typeid(PythonDict)) {
            return static_cast<int>(std::any_cast<PythonDict>(obj).len());
        } else if (obj.type() == typeid(std::string)) {
            return static_cast<int>(std::any_cast<std::string>(obj).length());
        } else {
            throw std::runtime_error("object of type \'" + std::string(obj.type().name()) + "\' has no len()");
        }
    }

    // Built-in function: str()
    std::any str(const std::any& obj) {
        return any_to_string(obj);
    }

    // Built-in function: int()
    std::any int_func(const std::any& obj) {
        if (obj.type() == typeid(int)) {
            return obj;
        } else if (obj.type() == typeid(double)) {
            return static_cast<int>(std::any_cast<double>(obj));
        } else if (obj.type() == typeid(bool)) {
            return std::any_cast<bool>(obj) ? 1 : 0;
        } else if (obj.type() == typeid(std::string)) {
            try {
                return std::stoi(std::any_cast<std::string>(obj));
            } catch (const std::exception&) {
                throw std::runtime_error("invalid literal for int() with base 10: \'" + std::any_cast<std::string>(obj) + "\'");
            }
        } else {
            throw std::runtime_error("int() argument must be a string, a bytes-like object or a number, not \'" + std::string(obj.type().name()) + "\'");
        }
    }

    // Built-in function: float()
    std::any float_func(const std::any& obj) {
        if (obj.type() == typeid(double)) {
            return obj;
        } else if (obj.type() == typeid(int)) {
            return static_cast<double>(std::any_cast<int>(obj));
        } else if (obj.type() == typeid(bool)) {
            return std::any_cast<bool>(obj) ? 1.0 : 0.0;
        } else if (obj.type() == typeid(std::string)) {
            try {
                return std::stod(std::any_cast<std::string>(obj));
            } catch (const std::exception&) {
                throw std::runtime_error("could not convert string to float: \'" + std::any_cast<std::string>(obj) + "\'");
            }
        } else {
            throw std::runtime_error("float() argument must be a string or a number, not \'" + std::string(obj.type().name()) + "\'");
        }
    }

    // Built-in function: bool()
    std::any bool_func(const std::any& obj) {
        if (obj.type() == typeid(bool)) {
            return obj;
        } else if (obj.type() == typeid(int)) {
            return std::any_cast<int>(obj) != 0;
        } else if (obj.type() == typeid(double)) {
            return std::any_cast<double>(obj) != 0.0;
        } else if (obj.type() == typeid(std::string)) {
            return !std::any_cast<std::string>(obj).empty();
        } else if (obj.type() == typeid(PythonList)) {
            return std::any_cast<PythonList>(obj).len() > 0;
        } else if (obj.type() == typeid(PythonDict)) {
            return std::any_cast<PythonDict>(obj).len() > 0;
        } else {
            return true; // Most objects are truthy by default
        }
    }

    // Built-in function: type()
    std::any type(const std::any& obj) {
        if (obj.type() == typeid(int)) {
            return std::string("<class \'int\'>");
        } else if (obj.type() == typeid(double)) {
            return std::string("<class \'float\'>");
        } else if (obj.type() == typeid(bool)) {
            return std::string("<class \'bool\'>");
        } else if (obj.type() == typeid(std::string)) {
            return std::string("<class \'str\'>");
        } else if (obj.type() == typeid(PythonList)) {
            return std::string("<class \'list\'>");
        } else if (obj.type() == typeid(PythonDict)) {
            return std::string("<class \'dict\'>");
        } else {
            return std::string("<class \'object\'>");
        }
    }

    // Built-in function: range() - simplified version
    PythonList range(int start, int stop, int step) {
        PythonList result;
        
        // Handle single argument case: range(stop)
        if (stop == -1) {
            stop = start;
            start = 0;
        }
        
        if (step > 0) {
            for (int i = start; i < stop; i += step) {
                result.append(i);
            }
        } else if (step < 0) {
            for (int i = start; i > stop; i += step) {
                result.append(i);
            }
        } else {
            throw std::runtime_error("range() arg 3 must not be zero");
        }
        
        return result;
    }

    // Arithmetic operations
    std::any add(const std::any& left, const std::any& right) {
        if (left.type() == typeid(int) && right.type() == typeid(int)) {
            return std::any_cast<int>(left) + std::any_cast<int>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(double)) {
            return std::any_cast<double>(left) + std::any_cast<double>(right);
        } else if (left.type() == typeid(int) && right.type() == typeid(double)) {
            return static_cast<double>(std::any_cast<int>(left)) + std::any_cast<double>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(int)) {
            return std::any_cast<double>(left) + static_cast<double>(std::any_cast<int>(right));
        } else if (left.type() == typeid(std::string) && right.type() == typeid(std::string)) {
            return std::any_cast<std::string>(left) + std::any_cast<std::string>(right);
        } else {
            throw std::runtime_error("Unsupported types for addition");
        }
    }

    std::any subtract(const std::any& left, const std::any& right) {
        if (left.type() == typeid(int) && right.type() == typeid(int)) {
            return std::any_cast<int>(left) - std::any_cast<int>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(double)) {
            return std::any_cast<double>(left) - std::any_cast<double>(right);
        } else if (left.type() == typeid(int) && right.type() == typeid(double)) {
            return static_cast<double>(std::any_cast<int>(left)) - std::any_cast<double>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(int)) {
            return std::any_cast<double>(left) - static_cast<double>(std::any_cast<int>(right));
        } else {
            throw std::runtime_error("Unsupported types for subtraction");
        }
    }

    std::any multiply(const std::any& left, const std::any& right) {
        if (left.type() == typeid(int) && right.type() == typeid(int)) {
            return std::any_cast<int>(left) * std::any_cast<int>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(double)) {
            return std::any_cast<double>(left) * std::any_cast<double>(right);
        } else if (left.type() == typeid(int) && right.type() == typeid(double)) {
            return static_cast<double>(std::any_cast<int>(left)) * std::any_cast<double>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(int)) {
            return std::any_cast<double>(left) * static_cast<double>(std::any_cast<int>(right));
        } else {
            throw std::runtime_error("Unsupported types for multiplication");
        }
    }

    std::any divide(const std::any& left, const std::any& right) {
        if (left.type() == typeid(int) && right.type() == typeid(int)) {
            if (std::any_cast<int>(right) == 0) throw std::runtime_error("division by zero");
            return std::any_cast<int>(left) / std::any_cast<int>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(double)) {
            if (std::any_cast<double>(right) == 0.0) throw std::runtime_error("division by zero");
            return std::any_cast<double>(left) / std::any_cast<double>(right);
        } else if (left.type() == typeid(int) && right.type() == typeid(double)) {
            if (std::any_cast<double>(right) == 0.0) throw std::runtime_error("division by zero");
            return static_cast<double>(std::any_cast<int>(left)) / std::any_cast<double>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(int)) {
            if (std::any_cast<int>(right) == 0) throw std::runtime_error("division by zero");
            return std::any_cast<double>(left) / static_cast<double>(std::any_cast<int>(right));
        } else {
            throw std::runtime_error("Unsupported types for division");
        }
    }

    std::any modulo(const std::any& left, const std::any& right) {
        if (left.type() == typeid(int) && right.type() == typeid(int)) {
            if (std::any_cast<int>(right) == 0) throw std::runtime_error("modulo by zero");
            return std::any_cast<int>(left) % std::any_cast<int>(right);
        } else {
            throw std::runtime_error("Unsupported types for modulo");
        }
    }

    // Comparison operations
    std::any compare_eq(const std::any& left, const std::any& right) {
        if (left.type() == typeid(int) && right.type() == typeid(int)) {
            return std::any_cast<int>(left) == std::any_cast<int>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(double)) {
            return std::any_cast<double>(left) == std::any_cast<double>(right);
        } else if (left.type() == typeid(std::string) && right.type() == typeid(std::string)) {
            return std::any_cast<std::string>(left) == std::any_cast<std::string>(right);
        } else if (left.type() == typeid(bool) && right.type() == typeid(bool)) {
            return std::any_cast<bool>(left) == std::any_cast<bool>(right);
        } else {
            // Attempt cross-type comparison if one is int and other is double
            if ((left.type() == typeid(int) && right.type() == typeid(double))) {
                return static_cast<double>(std::any_cast<int>(left)) == std::any_cast<double>(right);
            } else if ((left.type() == typeid(double) && right.type() == typeid(int))) {
                return std::any_cast<double>(left) == static_cast<double>(std::any_cast<int>(right));
            }
            return false; // Different types are not equal
        }
    }

    std::any compare_ne(const std::any& left, const std::any& right) {
        return !std::any_cast<bool>(compare_eq(left, right));
    }

    std::any compare_lt(const std::any& left, const std::any& right) {
        if (left.type() == typeid(int) && right.type() == typeid(int)) {
            return std::any_cast<int>(left) < std::any_cast<int>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(double)) {
            return std::any_cast<double>(left) < std::any_cast<double>(right);
        } else if (left.type() == typeid(int) && right.type() == typeid(double)) {
            return static_cast<double>(std::any_cast<int>(left)) < std::any_cast<double>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(int)) {
            return std::any_cast<double>(left) < static_cast<double>(std::any_cast<int>(right));
        } else {
            throw std::runtime_error("Unsupported types for comparison");
        }
    }

    std::any compare_le(const std::any& left, const std::any& right) {
        if (left.type() == typeid(int) && right.type() == typeid(int)) {
            return std::any_cast<int>(left) <= std::any_cast<int>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(double)) {
            return std::any_cast<double>(left) <= std::any_cast<double>(right);
        } else if (left.type() == typeid(int) && right.type() == typeid(double)) {
            return static_cast<double>(std::any_cast<int>(left)) <= std::any_cast<double>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(int)) {
            return std::any_cast<double>(left) <= static_cast<double>(std::any_cast<int>(right));
        } else {
            throw std::runtime_error("Unsupported types for comparison");
        }
    }

    std::any compare_gt(const std::any& left, const std::any& right) {
        if (left.type() == typeid(int) && right.type() == typeid(int)) {
            return std::any_cast<int>(left) > std::any_cast<int>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(double)) {
            return std::any_cast<double>(left) > std::any_cast<double>(right);
        } else if (left.type() == typeid(int) && right.type() == typeid(double)) {
            return static_cast<double>(std::any_cast<int>(left)) > std::any_cast<double>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(int)) {
            return std::any_cast<double>(left) > static_cast<double>(std::any_cast<int>(right));
        } else {
            throw std::runtime_error("Unsupported types for comparison");
        }
    }

    std::any compare_ge(const std::any& left, const std::any& right) {
        if (left.type() == typeid(int) && right.type() == typeid(int)) {
            return std::any_cast<int>(left) >= std::any_cast<int>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(double)) {
            return std::any_cast<double>(left) >= std::any_cast<double>(right);
        } else if (left.type() == typeid(int) && right.type() == typeid(double)) {
            return static_cast<double>(std::any_cast<int>(left)) >= std::any_cast<double>(right);
        } else if (left.type() == typeid(double) && right.type() == typeid(int)) {
            return std::any_cast<double>(left) >= static_cast<double>(std::any_cast<int>(right));
        } else {
            throw std::runtime_error("Unsupported types for comparison");
        }
    }

    // Logical operations
    std::any logical_and(const std::any& left, const std::any& right) {
        return std::any_cast<bool>(python_runtime::bool_func(left)) && std::any_cast<bool>(python_runtime::bool_func(right));
    }

    std::any logical_or(const std::any& left, const std::any& right) {
        return std::any_cast<bool>(python_runtime::bool_func(left)) || std::any_cast<bool>(python_runtime::bool_func(right));
    }

    std::any logical_not(const std::any& val) {
        return !std::any_cast<bool>(python_runtime::bool_func(val));
    }

    // Unary operations
    std::any negate(const std::any& val) {
        if (val.type() == typeid(int)) {
            return -std::any_cast<int>(val);
        } else if (val.type() == typeid(double)) {
            return -std::any_cast<double>(val);
        } else {
            throw std::runtime_error("Unsupported type for negation");
        }
    }

}


