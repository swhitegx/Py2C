#ifndef PYTHON_LIST_H
#define PYTHON_LIST_H

#include <any>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <stdexcept>

namespace python_runtime {

    class PythonList {
    private:
        std::vector<std::any> data;

    public:
        PythonList() = default;
        PythonList(const std::vector<std::any>& initial_data) : data(initial_data) {}

        // Python list methods
        size_t len() const { return data.size(); }
        std::any get(size_t index) const;
        void set(size_t index, const std::any& value);
        void append(const std::any& value);
        void extend(const PythonList& other);
        void insert(size_t index, const std::any& value);
        std::any pop(int index = -1);
        void remove(const std::any& value);
        void clear();
        int index(const std::any& value, size_t start = 0, size_t end = -1) const;
        size_t count(const std::any& value) const;
        void sort();
        void reverse();
        PythonList copy() const;

        // Operator overloads
        std::any operator[](size_t index) const { return get(index); }
        PythonList operator+(const PythonList& other) const;
        PythonList operator*(int n) const;

        // Comparison operators
        bool operator==(const PythonList& other) const;
        bool operator!=(const PythonList& other) const;
        bool operator<(const PythonList& other) const;
        bool operator<=(const PythonList& other) const;
        bool operator>(const PythonList& other) const;
        bool operator>=(const PythonList& other) const;

        // Iterators
        std::vector<std::any>::iterator begin() { return data.begin(); }
        std::vector<std::any>::iterator end() { return data.end(); }
        std::vector<std::any>::const_iterator begin() const { return data.cbegin(); }
        std::vector<std::any>::const_iterator end() const { return data.cend(); }

        // Utility
        std::string to_string() const;
    };

}

#endif // PYTHON_LIST_H
