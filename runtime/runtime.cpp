#include "runtime.h"
#include "builtin_functions.h"
#include <iostream>

namespace python_runtime {

    std::map<std::string, PythonFunction> function_table;
    std::map<std::string, std::any> global_scope;

    void register_function(const std::string& name, PythonFunction func) {
        function_table[name] = func;
    }

    PythonFunction get_function(const std::string& name) {
        if (function_table.count(name)) {
            return function_table.at(name);
        }
        throw std::runtime_error("NameError: name '" + name + "' is not defined");
    }

    void set_global_var(const std::string& name, const std::any& value) {
        global_scope[name] = value;
    }

    std::any get_global_var(const std::string& name) {
        if (global_scope.count(name)) {
            return global_scope.at(name);
        }
        throw std::runtime_error("NameError: name '" + name + "' is not defined");
    }

    void initialize_runtime() {
        // Register built-in functions
        register_function("print", [](const std::vector<std::any>& args) { return print(args); });
        register_function("len", [](const std::vector<std::any>& args) { 
            if (args.size() != 1) throw std::runtime_error("len() takes exactly one argument (0 given)");
            return len(args[0]); 
        });
        register_function("type", [](const std::vector<std::any>& args) { 
            if (args.size() != 1) throw std::runtime_error("type() takes exactly one argument (0 given)");
            return type(args[0]); 
        });
        register_function("str", [](const std::vector<std::any>& args) { 
            if (args.size() != 1) throw std::runtime_error("str() takes exactly one argument (0 given)");
            return str(args[0]); 
        });
        register_function("int", [](const std::vector<std::any>& args) { 
            if (args.size() != 1) throw std::runtime_error("int() takes exactly one argument (0 given)");
            return int_func(args[0]); 
        });
        register_function("float", [](const std::vector<std::any>& args) { 
            if (args.size() != 1) throw std::runtime_error("float() takes exactly one argument (0 given)");
            return float_func(args[0]); 
        });
        register_function("bool", [](const std::vector<std::any>& args) { 
            if (args.size() != 1) throw std::runtime_error("bool() takes exactly one argument (0 given)");
            return bool_func(args[0]); 
        });
    }

}
