#ifndef PYTHON_LIST_H
#define PYTHON_LIST_H

#include <vector>
#include <any>
#include <string>
#include <stdexcept>

namespace python_runtime {

    class PythonList {
    private:
        std::vector<std::any> items;

    public:
        // Constructor
        PythonList();
        PythonList(const std::vector<std::any>& init_items);

        // Append an item to the list
        void append(const std::any& item);

        // Get item at index
        std::any get(size_t index) const;

        // Set item at index
        void set(size_t index, const std::any& value);

        // Get length of the list
        size_t len() const;


        void clear();
        // Remove item at index
        void remove(size_t index);

        // Convert to string representation
        std::string to_string() const;

        // Iterator support
        std::vector<std::any>::iterator begin();
        std::vector<std::any>::iterator end();
        std::vector<std::any>::const_iterator begin() const;
        std::vector<std::any>::const_iterator end() const;
    };

}

#endif // PYTHON_LIST_H


