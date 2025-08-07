#ifndef PYTHON_RUNTIME_H
#define PYTHON_RUNTIME_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <any>
#include <functional>
#include <tuple>

namespace python_runtime {

    // Global symbol table for variables
    extern std::map<std::string, std::any> globals;

    // Basic print function
    std::any print(const std::any& val);

    // Function to convert std::any to string for debugging/printing
    std::string any_to_string(const std::any& val);

    // Function calling mechanism
    std::any call_function(const std::string& func_name, const std::vector<std::any>& args);

    // Helper to create a callable std::any from a C++ function
    template<typename R, typename... Args>
    std::any make_function(R (*f)(Args...)) {
        return std::function<R(Args...)>(f);
    }

    // Generic function wrapper for Python functions
    using PythonCallable = std::function<std::any(const std::vector<std::any>&)>;

    template<typename R, typename... Args>
    PythonCallable make_python_function(R (*f)(Args...)) {
        return [f](const std::vector<std::any>& args) -> std::any {
            if (args.size() != sizeof...(Args)) {
                throw std::runtime_error("Argument count mismatch");
            }

            // Use a helper to unpack args and call the function
            // This recursive lambda is a common C++17 pattern for unpacking parameter packs
            auto call_helper = [&](auto& func_ptr, auto& current_args, auto&&... unpacked_args) {
                if constexpr (sizeof...(unpacked_args) == sizeof...(Args)) {
                    return func_ptr(std::any_cast<Args>(unpacked_args)...);
                } else {
                    return call_helper(func_ptr, current_args, unpacked_args..., current_args[sizeof...(unpacked_args)]);
                }
            };
            return call_helper(f, args);
        };
    }
    // Placeholder for dynamic type system (e.g., type checking, conversions)
    // For now, we'll rely on std::any's type information and static_cast where needed.

    // Placeholder for basic data structures (list, dict, etc.)
    // These would be implemented as C++ classes that mimic Python behavior.

    // Placeholder for exception handling
    // This would involve custom exception classes and try-catch blocks.

}


#endif // PYTHON_RUNTIME_H


