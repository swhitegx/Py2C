#include "runtime.h"
#include "builtin_functions.h"

namespace python_runtime {

    // Global symbol table for variables
    std::map<std::string, std::any> globals;

    // Basic print function
    std::any print(const std::any& val) {
        std::cout << any_to_string(val) << std::endl;
        return {}; // Python print returns None
    }

    // Function to convert std::any to string for debugging/printing
    std::string any_to_string(const std::any& val) {
        if (val.type() == typeid(int)) {
            return std::to_string(std::any_cast<int>(val));
        } else if (val.type() == typeid(double)) {
            return std::to_string(std::any_cast<double>(val));
        } else if (val.type() == typeid(bool)) {
            return std::any_cast<bool>(val) ? "True" : "False";
        } else if (val.type() == typeid(std::string)) {
            return std::any_cast<std::string>(val);
        } else if (val.type() == typeid(const char*)) {
            return std::string(std::any_cast<const char*>(val));
        } else {
            return "<object>";
        }
    }

    // Function calling mechanism
    std::any call_function(const std::string& func_name, const std::vector<std::any>& args) {
        if (python_runtime::globals.count(func_name)) {
            std::any func_obj = python_runtime::globals[func_name];
            if (func_obj.type() == typeid(python_runtime::PythonCallable)) {
                auto func = std::any_cast<python_runtime::PythonCallable>(func_obj);
                return func(args);
            } else {
                throw std::runtime_error("Unsupported function type for: " + func_name);
            }
        } else {
            throw std::runtime_error("Undefined function: " + func_name);
        }
    }

}


