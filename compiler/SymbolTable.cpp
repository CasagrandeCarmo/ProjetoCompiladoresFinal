/* SymbolTable.cpp - Implementacao da Tabela de Simbolos */
#include "SymbolTable.h"
#include <iostream>
#include <cstdlib>

SymbolTable::SymbolTable() : nextAddress(0), numGlobals(0) {
    enterScope();  // Cria escopo global
}

void SymbolTable::enterScope() {
    scopes.push_back({});  // Adiciona novo escopo vazio
}

void SymbolTable::exitScope() {
    scopes.pop_back();  // Remove escopo atual
}

void SymbolTable::enterFunctionScope() {
    if (numGlobals == 0)
        numGlobals = nextAddress;  // Guarda qtd de globais na 1a funcao
    enterScope();
    nextAddress = numGlobals;  // Params e locais comecam apos os globais
}

bool SymbolTable::existsVariable(const std::string& name) {  // Busca em todos os escopos
    for (int i = scopes.size() - 1; i >= 0; i--) {
        if (scopes[i].count(name))
            return true;
    }
    return false;
}

bool SymbolTable::existsInCurrentScope(const std::string& name) {
    return scopes.back().count(name);
}

void SymbolTable::declareVariable(const std::string& name,
                                  const std::string& type) {
    Variable v;
    v.type = type;
    v.end_rel = nextAddress++;  // Atribui endereco e incrementa
    scopes.back()[name] = v;
}

Variable SymbolTable::getVariable(const std::string& name) {
    for (int i = scopes.size() - 1; i >= 0; i--) {
        if (scopes[i].count(name))
            return scopes[i][name];
    }
    std::cout << "Erro semantico: variavel '" << name
              << "' nao declarada\n";
    exit(1);
}

void SymbolTable::addProcedure(const std::string& name,
                               int prim_instr,
                               int n_params) {
    if (procedures.count(name)) {
        std::cout << "Erro semantico: procedimento '" << name
                  << "' ja declarado\n";
        exit(1);
    }
    procedures[name] = {prim_instr, n_params};
}

bool SymbolTable::existsProcedure(const std::string& name) {
    return procedures.count(name);
}

Procedure SymbolTable::getProcedure(const std::string& name) {
    return procedures[name];
}
