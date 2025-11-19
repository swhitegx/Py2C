#include "type_system.h"
#include "python_list.h"
#include "python_dict.h"
#include <sstream>
#include <iostream>

namespace python_runtime {

    PythonType get_python_type(const std::any& obj) {
        if (!obj.has_value()) {
            return PythonType::NONE;
        }
        
        const std::type_info& type = obj.type();
        
        if (type == typeid(bool)) {
            return PythonType::BOOL;
        } else if (type == typeid(int) || type == typeid(long) || type == typeid(long long)) {
            return PythonType::INT;
        } else if (type == typeid(float) || type == typeid(double)) {
            return PythonType::FLOAT;
        } else if (type == typeid(std::string) || type == typeid(const char*)) {
            return PythonType::STRING;
        } else if (type == typeid(PythonList)) {
            return PythonType::LIST;
        } else if (type == typeid(PythonDict)) {
            return PythonType::DICT;
        } else {
            return PythonType::OBJECT;
        }
    }

    TypeInfo get_type_info(const std::any& obj) {
        PythonType type = get_python_type(obj);
        TypeInfo info;
        info.type = type;
        
        switch (type) {
            case PythonType::NONE:
                info.name = "NoneType";
                info.is_numeric = false;
                info.is_iterable = false;
                info.is_callable = false;
                break;
            case PythonType::BOOL:
                info.name = "bool";
                info.is_numeric = true;
                info.is_iterable = false;
                info.is_callable = false;
                break;
            case PythonType::INT:
                info.name = "int";
                info.is_numeric = true;
                info.is_iterable = false;
                info.is_callable = false;
                break;
            case PythonType::FLOAT:
                info.name = "float";
                info.is_numeric = true;
                info.is_iterable = false;
                info.is_callable = false;
                break;
            case PythonType::STRING:
                info.name = "str";
                info.is_numeric = false;
                info.is_iterable = true;
                info.is_callable = false;
                break;
            case PythonType::LIST:
                info.name = "list";
                info.is_numeric = false;
                info.is_iterable = true;
                info.is_callable = false;
                break;
            case PythonType::DICT:
                info.name = "dict";
                info.is_numeric = false;
                info.is_iterable = true;
                info.is_callable = false;
                break;
            default:
                info.name = "object";
                info.is_numeric = false;
                info.is_iterable = false;
                info.is_callable = false;
                break;
        }
        
        return info;
    }

    bool is_numeric(const std::any& obj) {
        PythonType type = get_python_type(obj);
        return type == PythonType::BOOL || type == PythonType::INT || type == PythonType::FLOAT;
    }

    bool is_iterable(const std::any& obj) {
        PythonType type = get_python_type(obj);
        return type == PythonType::STRING || type == PythonType::LIST || type == PythonType::DICT || type == PythonType::TUPLE || type == PythonType::SET;
    }

    bool is_callable(const std::any& obj) {
        PythonType type = get_python_type(obj);
        return type == PythonType::FUNCTION || type == PythonType::CLASS;
    }

    bool is_string_like(const std::any& obj) {
        PythonType type = get_python_type(obj);
        return type == PythonType::STRING;
    }

    std::any to_int(const std::any& obj) {
        PythonType type = get_python_type(obj);
        
        switch (type) {
            case PythonType::INT:
                return obj;
            case PythonType::BOOL:
                return std::any_cast<bool>(obj) ? 1 : 0;
            case PythonType::FLOAT:
                return static_cast<int>(std::any_cast<double>(obj));
            case PythonType::STRING: {
                std::string str = std::any_cast<std::string>(obj);
                try {
                    return std::stoi(str);
                } catch (const std::exception&) {
                    throw std::runtime_error("invalid literal for int() with base 10: '" + str + "'");
                }
            }
            default:
                throw std::runtime_error("int() argument must be a string, a bytes-like object or a number, not '" + get_type_info(obj).name + "'");
        }
    }

    std::any to_float(const std::any& obj) {
        PythonType type = get_python_type(obj);
        
        switch (type) {
            case PythonType::FLOAT:
                return obj;
            case PythonType::INT:
                return static_cast<double>(std::any_cast<int>(obj));
            case PythonType::BOOL:
                return std::any_cast<bool>(obj) ? 1.0 : 0.0;
            case PythonType::STRING: {
                std::string str = std::any_cast<std::string>(obj);
                try {
                    return std::stod(str);
                } catch (const std::exception&) {
                    throw std::runtime_error("could not convert string to float: '" + str + "'");
                }
            }
            default:
                throw std::runtime_error("float() argument must be a string or a number, not '" + get_type_info(obj).name + "'");
        }
    }

    std::any to_string(const std::any& obj) {
        PythonType type = get_python_type(obj);
        
        switch (type) {
            case PythonType::STRING:
                return obj;
            case PythonType::INT:
                return std::to_string(std::any_cast<int>(obj));
            case PythonType::FLOAT:
                return std::to_string(std::any_cast<double>(obj));
            case PythonType::BOOL:
                return std::any_cast<bool>(obj) ? std::string("True") : std::string("False");
            case PythonType::NONE:
                return std::string("None");
            case PythonType::LIST: {
                return std::any_cast<PythonList>(obj).to_string();
            }
            case PythonType::DICT: {
                return std::any_cast<PythonDict>(obj).to_string();
            }
            default:
                return std::string("<object>");
        }
    }

    std::any to_bool(const std::any& obj) {
        PythonType type = get_python_type(obj);
        
        switch (type) {
            case PythonType::BOOL:
                return obj;
            case PythonType::INT:
                return std::any_cast<int>(obj) != 0;
            case PythonType::FLOAT:
                return std::any_cast<double>(obj) != 0.0;
            case PythonType::STRING:
                return !std::any_cast<std::string>(obj).empty();
            case PythonType::LIST: {
                return std::any_cast<PythonList>(obj).len() > 0;
            }
            case PythonType::DICT: {
                return std::any_cast<PythonDict>(obj).len() > 0;
            }
            case PythonType::NONE:
                return false;
            default:
                return true; // Most objects are truthy by default
        }
    }

    std::any safe_cast(const std::any& obj, PythonType target_type) {
        if (get_python_type(obj) == target_type) {
            return obj;
        }

        switch (target_type) {
            case PythonType::INT:
                return to_int(obj);
            case PythonType::FLOAT:
                return to_float(obj);
            case PythonType::STRING:
                return to_string(obj);
            case PythonType::BOOL:
                return to_bool(obj);
            case PythonType::ANY:
                return obj;
            default:
                throw std::runtime_error("Cannot convert to requested type");
        }
    }

    std::any promote_types(const std::any& left, const std::any& right) {
        PythonType left_type = get_python_type(left);
        PythonType right_type = get_python_type(right);
        
        // If both are the same type, no promotion needed
        if (left_type == right_type) {
            return left; // Return the type (we just need the type info)
        }
        
        // Numeric type promotion hierarchy: bool < int < float
        if (is_numeric(left) && is_numeric(right)) {
            if (left_type == PythonType::FLOAT || right_type == PythonType::FLOAT) {
                return std::any(0.0); // Return float type
            } else if (left_type == PythonType::INT || right_type == PythonType::INT) {
                return std::any(0); // Return int type
            } else {
                return std::any(false); // Return bool type
            }
        }
        
        // String concatenation
        if (left_type == PythonType::STRING || right_type == PythonType::STRING) {
            return std::any(std::string("")); // Return string type
        }
        
        // No promotion possible
        throw std::runtime_error("Cannot promote types for operation");
    }

    bool are_types_compatible(const std::any& left, const std::any& right, const std::string& operation) {
        PythonType left_type = get_python_type(left);
        PythonType right_type = get_python_type(right);
        
        if (operation == "add" || operation == "+") {
            // Addition is compatible for numeric types and strings
            return (is_numeric(left) && is_numeric(right)) || 
                   (left_type == PythonType::STRING && right_type == PythonType::STRING);
        } else if (operation == "subtract" || operation == "multiply" || operation == "divide" || operation == "modulo") {
            // Arithmetic operations are only compatible for numeric types
            return is_numeric(left) && is_numeric(right);
        } else if (operation == "compare") {
            // Comparison is compatible for same types or numeric types
            return left_type == right_type || (is_numeric(left) && is_numeric(right));
        }
        
        return false;
    }

}
