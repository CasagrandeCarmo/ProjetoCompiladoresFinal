/* CodeGenerator.cpp - Implementacao do Gerador de Codigo */
#include "CodeGenerator.h"
#include <fstream>

CodeGenerator::CodeGenerator() : labelCounter(0) {}

int CodeGenerator::getNextInstr() {  // Retorna indice da proxima instrucao (0-based)
    return code.size();
}

std::string CodeGenerator::newLabel() {
    return "L" + std::to_string(labelCounter++);
}

void CodeGenerator::emit(const std::string& instr) {
    code.push_back(instr);
}

void CodeGenerator::emitLabel(const std::string& label) {
    code.push_back(label + ":");
}

void CodeGenerator::backpatch(int pos, int target, const std::string& comment) {
    // Preenche instrucao incompleta (ex: DSVI sem destino) com valor correto
    code[pos] += " " + std::to_string(target) + comment;
}

void CodeGenerator::save(const std::string& filename) {
    std::ofstream out(filename);
    for (auto& i : code)
        out << i << "\n";
    out.close();
}
