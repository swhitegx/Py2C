#ifndef PYTHON_RUNTIME_H
#define PYTHON_RUNTIME_H

#include <any>
#include <vector>
#include <map>
#include <string>
#include <functional>
#include "type_system.h"
#include "builtin_functions.h"

namespace python_runtime {

    // Type alias for a Python-callable function
    using PythonFunction = std::function<std::any(const std::vector<std::any>&)>;

    // Global symbol table for functions
    extern std::map<std::string, PythonFunction> function_table;

    // Global symbol table for variables
    extern std::map<std::string, std::any> global_scope;

    // Function to register a function in the symbol table
    void register_function(const std::string& name, PythonFunction func);

    // Function to get a function from the symbol table
    PythonFunction get_function(const std::string& name);

    // Function to set a variable in the global scope
    void set_global_var(const std::string& name, const std::any& value);

    // Function to get a variable from the global scope
    std::any get_global_var(const std::string& name);

    // Function to initialize the runtime (e.g., register built-in functions)
    void initialize_runtime();

}

#endif // PYTHON_RUNTIME_H
