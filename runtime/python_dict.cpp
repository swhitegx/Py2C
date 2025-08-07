#include "python_dict.h"
#include "python_list.h" // Added this include
#include <sstream>
#include <stdexcept>
#include <typeinfo>
#include <unordered_map>

namespace python_runtime {

    PythonDict::PythonDict() = default;

    PythonDict::PythonDict(const std::map<std::string, std::any>& init_items) : items(init_items) {}

    std::any PythonDict::get(const std::string& key) const {
        auto it = items.find(key);
        if (it == items.end()) {
            throw std::runtime_error("KeyError: '" + key + "'");
        }
        return it->second;
    }

    void PythonDict::set(const std::string& key, const std::any& value) {
        items[key] = value;
    }

    bool PythonDict::has_key(const std::string& key) const {
        return items.find(key) != items.end();
    }

    size_t PythonDict::len() const {
        return items.size();
    }

    void PythonDict::remove(const std::string& key) {
        auto it = items.find(key);
        if (it == items.end()) {
            throw std::runtime_error("KeyError: '" + key + "'");
        }
        items.erase(it);
    }

    std::string PythonDict::to_string() const {
        std::stringstream ss;
        ss << "{";
        bool first = true;
        for (const auto& pair : items) {
            if (!first) {
                ss << ", ";
            }
            ss << "'" << pair.first << "': ";
            // Attempt to convert std::any to string for display
            if (pair.second.type() == typeid(int)) {
                ss << std::any_cast<int>(pair.second);
            } else if (pair.second.type() == typeid(double)) {
                ss << std::any_cast<double>(pair.second);
            } else if (pair.second.type() == typeid(bool)) {
                ss << (std::any_cast<bool>(pair.second) ? "True" : "False");
            } else if (pair.second.type() == typeid(std::string)) {
                ss << "'" << std::any_cast<std::string>(pair.second) << "'";
            } else if (pair.second.type() == typeid(python_runtime::PythonList)) {
                ss << std::any_cast<python_runtime::PythonList>(pair.second).to_string();
            } else if (pair.second.type() == typeid(python_runtime::PythonDict)) {
                ss << std::any_cast<python_runtime::PythonDict>(pair.second).to_string();
            } else {
                ss << "<object>"; // Fallback for unsupported types
            }
            first = false;
        }
        ss << "}";
        return ss.str();
    }

    std::map<std::string, std::any>::iterator PythonDict::begin() {
        return items.begin();
    }

    std::map<std::string, std::any>::iterator PythonDict::end() {
        return items.end();
    }

    std::map<std::string, std::any>::const_iterator PythonDict::begin() const {
        return items.begin();
    }

    std::map<std::string, std::any>::const_iterator PythonDict::end() const {
        return items.end();
    }

}


