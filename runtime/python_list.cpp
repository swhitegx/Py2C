#include "python_list.h"
#include <sstream>
#include <stdexcept>
#include <typeinfo>

namespace python_runtime {

    PythonList::PythonList() = default;

    PythonList::PythonList(const std::vector<std::any>& init_items) : items(init_items) {}

    void PythonList::append(const std::any& item) {
        items.push_back(item);
    }

    std::any PythonList::get(size_t index) const {
        if (index >= items.size()) {
            throw std::out_of_range("list index out of range");
        }
        return items[index];
    }

    void PythonList::set(size_t index, const std::any& value) {
        if (index >= items.size()) {
            throw std::out_of_range("list assignment index out of range");
        }
        items[index] = value;
    }

    size_t PythonList::len() const {
        return items.size();
    }

    void PythonList::clear() {
        items.clear();
    }

    void PythonList::remove(size_t index) {
        if (index >= items.size()) {
            throw std::out_of_range("list index out of range");
        }
        items.erase(items.begin() + index);
    }

    std::string PythonList::to_string() const {
        std::stringstream ss;
        ss << "[";
        for (size_t i = 0; i < items.size(); ++i) {
            // Attempt to convert std::any to string for display
            if (items[i].type() == typeid(int)) {
                ss << std::any_cast<int>(items[i]);
            } else if (items[i].type() == typeid(double)) {
                ss << std::any_cast<double>(items[i]);
            } else if (items[i].type() == typeid(bool)) {
                ss << (std::any_cast<bool>(items[i]) ? "True" : "False");
            } else if (items[i].type() == typeid(std::string)) {
                ss << "'" << std::any_cast<std::string>(items[i]) << "'";
            } else if (items[i].type() == typeid(python_runtime::PythonList)) {
                ss << std::any_cast<python_runtime::PythonList>(items[i]).to_string();
            } else {
                ss << "<object>"; // Fallback for unsupported types
            }
            if (i < items.size() - 1) {
                ss << ", ";
            }
        }
        ss << "]";
        return ss.str();
    }

    std::vector<std::any>::iterator PythonList::begin() {
        return items.begin();
    }

    std::vector<std::any>::iterator PythonList::end() {
        return items.end();
    }

    std::vector<std::any>::const_iterator PythonList::begin() const {
        return items.begin();
    }

    std::vector<std::any>::const_iterator PythonList::end() const {
        return items.end();
    }

}


