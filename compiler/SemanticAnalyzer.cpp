/* SemanticAnalyzer.cpp - Implementacao do Analisador Semantico */
#include "SemanticAnalyzer.h"
#include <iostream>
#include <cstdlib>

SemanticAnalyzer::SemanticAnalyzer(SymbolTable& t) : table(t) {}

bool SemanticAnalyzer::isNumeric(const std::string& t) {  // Verifica se tipo e numerico
    return t == "int" || t == "real";
}

void SemanticAnalyzer::declareVariable(const std::string& name,
                                       const std::string& type) {
    table.declareVariable(name, type);
}

std::string SemanticAnalyzer::useVariable(const std::string& name) {
    return table.getVariable(name).type;
}

void SemanticAnalyzer::checkAssignment(const std::string& name,
                                       const std::string& exprType) {
    if (table.existsVariable(name)) {
        std::string varType = table.getVariable(name).type;
        if (varType == "int" && exprType == "real") {
            std::cout << "Erro semantico: atribuicao invalida\n";
            exit(1);
        }
    } else {
        table.declareVariable(name, exprType);
    }
}

std::string SemanticAnalyzer::resultType(const std::string& t1,
                                         const std::string&,
                                         const std::string& t2) {
    if (!isNumeric(t1) || !isNumeric(t2)) {
        std::cout << "Erro semantico: operacao invalida\n";
        exit(1);
    }
    return (t1 == "real" || t2 == "real") ? "real" : "int";
}

void SemanticAnalyzer::checkComparison(const std::string& t1,
                                       const std::string& t2) {
    if (!isNumeric(t1) || !isNumeric(t2)) {
        std::cout << "Erro semantico: comparacao invalida\n";
        exit(1);
    }
}
