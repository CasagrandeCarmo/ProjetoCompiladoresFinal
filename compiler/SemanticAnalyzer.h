/* SemanticAnalyzer.h - Analisador Semantico: verifica regras de tipos */
#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "SymbolTable.h"
#include <string>

class SemanticAnalyzer {
private:
    SymbolTable& table;
    bool isNumeric(const std::string& t);

public:
    SemanticAnalyzer(SymbolTable& t);

    void declareVariable(const std::string& name, const std::string& type);
    std::string useVariable(const std::string& name);

    void checkAssignment(const std::string& name,
                         const std::string& exprType);

    std::string resultType(const std::string& t1,
                           const std::string& op,
                           const std::string& t2);

    void checkComparison(const std::string& t1,
                         const std::string& t2);
};

#endif
