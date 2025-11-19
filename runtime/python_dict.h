#ifndef PYTHON_DICT_H
#define PYTHON_DICT_H

#include <any>
#include <map>
#include <string>
#include <stdexcept>

namespace python_runtime {

    // Forward declaration for PythonList to avoid circular dependency
    class PythonList;

    class PythonDict {
    private:
        // Using std::map<std::string, std::any> for simplicity, 
        // but a real Python dict would need a custom hashable key type.
        std::map<std::string, std::any> data;

    public:
        PythonDict() = default;
        PythonDict(const std::map<std::string, std::any>& initial_data) : data(initial_data) {}

        // Python dict methods
        size_t len() const { return data.size(); }
        std::any get(const std::any& key) const;
        void set(const std::any& key, const std::any& value);
        std::any pop(const std::any& key);
        void clear();
        bool contains(const std::any& key) const;
        PythonList keys() const;
        PythonList values() const;
        PythonList items() const;
        PythonDict copy() const;

        // Operator overloads
        std::any operator[](const std::any& key) const { return get(key); }

        // Comparison operators
        bool operator==(const PythonDict& other) const;
        bool operator!=(const PythonDict& other) const;

        // Utility
        std::string to_string() const;
    };

}

#endif // PYTHON_DICT_H
