#ifndef PYTHON_DICT_H
#define PYTHON_DICT_H

#include <map>
#include <any>
#include <string>
#include <stdexcept>

namespace python_runtime {

    class PythonDict {
    private:
        std::map<std::string, std::any> items;

    public:
        // Constructor
        PythonDict();
        PythonDict(const std::map<std::string, std::any>& init_items);

        // Get item by key
        std::any get(const std::string& key) const;

        // Set item by key
        void set(const std::string& key, const std::any& value);

        // Check if key exists
        bool has_key(const std::string& key) const;

        // Get length of the dictionary
        size_t len() const;

        // Remove item by key
        void remove(const std::string& key);

        // Convert to string representation
        std::string to_string() const;

        // Iterator support
        std::map<std::string, std::any>::iterator begin();
        std::map<std::string, std::any>::iterator end();
        std::map<std::string, std::any>::const_iterator begin() const;
        std::map<std::string, std::any>::const_iterator end() const;
    };

}

#endif // PYTHON_DICT_H


