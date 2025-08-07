#include "symbol_table.h"

SymbolTable::SymbolTable(std::shared_ptr<SymbolTable> parent) : parent(parent) {}

void SymbolTable::define(const std::string& name, SymbolType type, const std::string& dataType) {
    symbols[name] = std::make_shared<Symbol>(name, type, dataType);
}

std::shared_ptr<Symbol> SymbolTable::lookup(const std::string& name) {
    auto it = symbols.find(name);
    if (it != symbols.end()) {
        return it->second;
    }
    
    if (parent) {
        return parent->lookup(name);
    }
    
    return nullptr;
}

bool SymbolTable::exists(const std::string& name) {
    return lookup(name) != nullptr;
}

void SymbolTable::markInitialized(const std::string& name) {
    auto symbol = lookup(name);
    if (symbol) {
        symbol->initialized = true;
    }
}

