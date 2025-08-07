#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <unordered_map>
#include <memory>

enum SymbolType {
    SYMBOL_VARIABLE,
    SYMBOL_FUNCTION,
    SYMBOL_CLASS,
    SYMBOL_PARAMETER
};

struct Symbol {
    std::string name;
    SymbolType type;
    std::string dataType; // For type checking
    bool initialized;
    
    Symbol(const std::string& n, SymbolType t, const std::string& dt = "unknown") 
        : name(n), type(t), dataType(dt), initialized(false) {}
};

class SymbolTable {
private:
    std::unordered_map<std::string, std::shared_ptr<Symbol>> symbols;
    std::shared_ptr<SymbolTable> parent;

public:
    SymbolTable(std::shared_ptr<SymbolTable> parent = nullptr);
    
    void define(const std::string& name, SymbolType type, const std::string& dataType = "unknown");
    std::shared_ptr<Symbol> lookup(const std::string& name);
    bool exists(const std::string& name);
    void markInitialized(const std::string& name);
    
    std::shared_ptr<SymbolTable> getParent() const { return parent; }
};

#endif

