/* VirtualMachine.h - Maquina Virtual: executa codigo MaqHipo */
#ifndef VIRTUAL_MACHINE_H
#define VIRTUAL_MACHINE_H

#include <string>
#include <vector>
#include <fstream>

class VirtualMachine {
private:
    std::vector<std::string> program;
    std::vector<double> D;   // Pilha de dados (MaqHipo)
    std::vector<int> P;      // Pilha de retorno (chamadas de funcao)

    int pc;   // Program counter
    int s;    // Topo da pilha D (indice)

    std::ifstream inputStream;
    bool useFileInput;

    void loadProgram(const std::string& file);

public:
    VirtualMachine(const std::string& programFile,
                   const std::string& inputDataFile = "");
    void run();
};

#endif
