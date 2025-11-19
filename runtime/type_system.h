#ifndef PYTHON_TYPE_SYSTEM_H
#define PYTHON_TYPE_SYSTEM_H

#include <any>
#include <string>
#include <typeinfo>
#include <stdexcept>

namespace python_runtime {

    // Python type enumeration
    enum class PythonType {
        NONE,
        BOOL,
        INT,
        FLOAT,
        STRING,
        LIST,
        DICT,
        TUPLE,
        SET,
        FUNCTION,
        CLASS,
        MODULE,
        OBJECT,
        ANY
    };

    // Type information structure
    struct TypeInfo {
        PythonType type;
        std::string name;
        bool is_numeric;
        bool is_iterable;
        bool is_callable;
    };

    // Get Python type from std::any
    PythonType get_python_type(const std::any& obj);

    // Get type information
    TypeInfo get_type_info(const std::any& obj);

    // Type checking functions
    bool is_numeric(const std::any& obj);
    bool is_iterable(const std::any& obj);
    bool is_callable(const std::any& obj);
    bool is_string_like(const std::any& obj);

    // Type conversion functions
    std::any to_int(const std::any& obj);
    std::any to_float(const std::any& obj);
    std::any to_string(const std::any& obj);
    std::any to_bool(const std::any& obj);

    // Safe type casting with automatic conversion
    std::any safe_cast(const std::any& obj, PythonType target_type);

    // Type promotion for arithmetic operations
    std::any promote_types(const std::any& left, const std::any& right);

    // Check if two types are compatible for operations
    bool are_types_compatible(const std::any& left, const std::any& right, const std::string& operation);

}

#endif // PYTHON_TYPE_SYSTEM_H


