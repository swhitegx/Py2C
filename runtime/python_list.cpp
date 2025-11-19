#include "python_list.h"
#include "type_system.h"
#include <iostream>

namespace python_runtime {

    // Forward declaration of compare_eq from builtin_functions.cpp
    extern std::any compare_eq(const std::any& left, const std::any& right);
    extern std::any compare_lt(const std::any& left, const std::any& right);

    std::any PythonList::get(size_t index) const {
        if (index >= data.size()) {
            throw std::out_of_range("list index out of range");
        }
        return data[index];
    }

    void PythonList::set(size_t index, const std::any& value) {
        if (index >= data.size()) {
            throw std::out_of_range("list index out of range");
        }
        data[index] = value;
    }

    void PythonList::append(const std::any& value) {
        data.push_back(value);
    }

    void PythonList::extend(const PythonList& other) {
        data.insert(data.end(), other.data.begin(), other.data.end());
    }

    void PythonList::insert(size_t index, const std::any& value) {
        if (index > data.size()) {
            index = data.size();
        }
        data.insert(data.begin() + index, value);
    }

    std::any PythonList::pop(int index) {
        if (data.empty()) {
            throw std::out_of_range("pop from empty list");
        }
        size_t actual_index;
        if (index == -1) {
            actual_index = data.size() - 1;
        } else {
            if (index < 0) {
                actual_index = data.size() + index;
            } else {
                actual_index = index;
            }
        }

        if (actual_index >= data.size()) {
            throw std::out_of_range("pop index out of range");
        }

        std::any value = data[actual_index];
        data.erase(data.begin() + actual_index);
        return value;
    }

    void PythonList::remove(const std::any& value) {
        for (auto it = data.begin(); it != data.end(); ++it) {
            // Use the generic compare_eq function
            if (std::any_cast<bool>(compare_eq(*it, value))) {
                data.erase(it);
                return;
            }
        }
        throw std::runtime_error("list.remove(x): x not in list");
    }

    void PythonList::clear() {
        data.clear();
    }

    int PythonList::index(const std::any& value, size_t start, size_t end) const {
        size_t actual_end = (end == (size_t)-1) ? data.size() : end;
        for (size_t i = start; i < actual_end; ++i) {
            if (std::any_cast<bool>(compare_eq(data[i], value))) {
                return i;
            }
        }
        throw std::runtime_error("list.index(x): x not in list");
    }

    size_t PythonList::count(const std::any& value) const {
        size_t count = 0;
        for (const auto& item : data) {
            if (std::any_cast<bool>(compare_eq(item, value))) {
                count++;
            }
        }
        return count;
    }

    void PythonList::sort() {
        // Sorting is complex due to dynamic types. Leaving as a placeholder.
        // throw std::runtime_error("list.sort() not implemented yet");
    }

    void PythonList::reverse() {
        std::reverse(data.begin(), data.end());
    }

    PythonList PythonList::copy() const {
        return PythonList(data);
    }

    PythonList PythonList::operator+(const PythonList& other) const {
        PythonList result = *this;
        result.extend(other);
        return result;
    }

    PythonList PythonList::operator*(int n) const {
        PythonList result;
        for (int i = 0; i < n; ++i) {
            result.extend(*this);
        }
        return result;
    }

    bool PythonList::operator==(const PythonList& other) const {
        if (data.size() != other.data.size()) {
            return false;
        }
        for (size_t i = 0; i < data.size(); ++i) {
            if (!std::any_cast<bool>(compare_eq(data[i], other.data[i]))) {
                return false;
            }
        }
        return true;
    }

    bool PythonList::operator!=(const PythonList& other) const {
        return !(*this == other);
    }

    bool PythonList::operator<(const PythonList& other) const {
        for (size_t i = 0; i < data.size() && i < other.data.size(); ++i) {
            if (std::any_cast<bool>(compare_lt(data[i], other.data[i]))) {
                return true;
            }
            if (std::any_cast<bool>(compare_lt(other.data[i], data[i]))) {
                return false;
            }
        }
        return data.size() < other.data.size();
    }

    bool PythonList::operator<=(const PythonList& other) const {
        return (*this < other) || (*this == other);
    }

    bool PythonList::operator>(const PythonList& other) const {
        return !(*this <= other);
    }

    bool PythonList::operator>=(const PythonList& other) const {
        return !(*this < other);
    }

    std::string PythonList::to_string() const {
        std::stringstream ss;
        ss << "[";
        for (size_t i = 0; i < data.size(); ++i) {
            ss << std::any_cast<std::string>(python_runtime::to_string(data[i]));
            if (i < data.size() - 1) {
                ss << ", ";
            }
        }
        ss << "]";
        return ss.str();
    }

}
