#include "python_dict.h"
#include "python_list.h"
#include "type_system.h"
#include <sstream>
#include <iostream>

namespace python_runtime {

    // Forward declaration of compare_eq from builtin_functions.cpp
    extern std::any compare_eq(const std::any& left, const std::any& right);

    // Helper to convert std::any key to std::string for std::map
    // This is a simplification and needs to be replaced with a proper hashable key type.
    std::string key_to_string(const std::any& key) {
        try {
            return std::any_cast<std::string>(to_string(key));
        } catch (const std::exception& e) {
            throw std::runtime_error("Dictionary key must be hashable and convertible to string: " + std::string(e.what()));
        }
    }

    std::any PythonDict::get(const std::any& key) const {
        std::string str_key = key_to_string(key);
        auto it = data.find(str_key);
        if (it == data.end()) {
            throw std::out_of_range("KeyError: '" + str_key + "'");
        }
        return it->second;
    }

    void PythonDict::set(const std::any& key, const std::any& value) {
        std::string str_key = key_to_string(key);
        data[str_key] = value;
    }

    std::any PythonDict::pop(const std::any& key) {
        std::string str_key = key_to_string(key);
        auto it = data.find(str_key);
        if (it == data.end()) {
            throw std::out_of_range("KeyError: '" + str_key + "'");
        }
        std::any value = it->second;
        data.erase(it);
        return value;
    }

    void PythonDict::clear() {
        data.clear();
    }

    bool PythonDict::contains(const std::any& key) const {
        std::string str_key = key_to_string(key);
        return data.count(str_key) > 0;
    }

    PythonList PythonDict::keys() const {
        std::vector<std::any> key_list;
        for (const auto& pair : data) {
            key_list.push_back(pair.first); // pair.first is std::string
        }
        return PythonList(key_list);
    }

    PythonList PythonDict::values() const {
        std::vector<std::any> value_list;
        for (const auto& pair : data) {
            value_list.push_back(pair.second);
        }
        return PythonList(value_list);
    }

    PythonList PythonDict::items() const {
        std::vector<std::any> item_list;
        for (const auto& pair : data) {
            // Representing item as a list/tuple of [key, value]
            // This is a simplification. A proper Python tuple type is needed.
            std::vector<std::any> item = {pair.first, pair.second};
            item_list.push_back(item); 
        }
        return PythonList(item_list);
    }

    PythonDict PythonDict::copy() const {
        return PythonDict(data);
    }

    bool PythonDict::operator==(const PythonDict& other) const {
        if (data.size() != other.data.size()) {
            return false;
        }
        for (const auto& pair : data) {
            std::string key = pair.first;
            auto other_it = other.data.find(key);
            if (other_it == other.data.end()) {
                return false;
            }
            // Use the generic compare_eq function for value comparison
            if (!std::any_cast<bool>(compare_eq(pair.second, other_it->second))) {
                return false;
            }
        }
        return true;
    }

    bool PythonDict::operator!=(const PythonDict& other) const {
        return !(*this == other);
    }

    std::string PythonDict::to_string() const {
        std::stringstream ss;
        ss << "{";
        bool first = true;
        for (const auto& pair : data) {
            if (!first) {
                ss << ", ";
            }
            // Key is already a string
            ss << std::any_cast<std::string>(python_runtime::to_string(pair.first)) << ": " << std::any_cast<std::string>(python_runtime::to_string(pair.second));
            first = false;
        }
        ss << "}";
        return ss.str();
    }

}
