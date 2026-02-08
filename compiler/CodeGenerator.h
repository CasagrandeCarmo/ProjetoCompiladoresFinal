/* CodeGenerator.h - Gerador de Codigo: emite instrucoes da MaqHipo */
#ifndef CODE_GENERATOR_H
#define CODE_GENERATOR_H

#include <string>
#include <vector>

class CodeGenerator {
private:
    std::vector<std::string> code;  // Lista de instrucoes geradas
    int labelCounter;
public:
    CodeGenerator();

    int getNextInstr();
    std::string newLabel();

    void emit(const std::string& instr);
    void emitLabel(const std::string& label);

    void backpatch(int pos, int target, const std::string& comment = "");
    void save(const std::string& filename);
};

#endif
