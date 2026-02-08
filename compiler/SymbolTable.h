/* SymbolTable.h - Tabela de Simbolos: armazena variaveis e funcoes */
#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <unordered_map>
#include <vector>

struct Variable {
    std::string type;   // Tipo: "real" ou "int"
    int end_rel;        // Endereco na pilha D da MaqHipo
};

struct Procedure {
    int prim_instr;   // Indice da 1a instrucao no codigo objeto
    int n_params;     // Numero de parametros
};

class SymbolTable {
private:
    std::vector<std::unordered_map<std::string, Variable>> scopes;  // Pilha de escopos
    std::unordered_map<std::string, Procedure> procedures;
    int nextAddress;
    int numGlobals;

public:
    SymbolTable();

    /* escopo */
    void enterScope();
    void exitScope();
    void enterFunctionScope();

    /* variáveis */
    bool existsVariable(const std::string& name);
    bool existsInCurrentScope(const std::string& name);
    void declareVariable(const std::string& name, const std::string& type);
    Variable getVariable(const std::string& name);

    /* procedimentos */
    void addProcedure(const std::string& name, int prim_instr, int n_params);
    bool existsProcedure(const std::string& name);
    Procedure getProcedure(const std::string& name);

    int getNumGlobals() const { return numGlobals; }
    void setNumGlobals(int n) { numGlobals = n; }
    int getNextAddress() const { return nextAddress; }
    int getScopeSize() const {
        return (numGlobals > 0) ? (nextAddress - numGlobals) : 0;
    }
};

#endif
