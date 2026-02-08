/* VirtualMachine.cpp - Implementacao da Maquina Virtual MaqHipo */
#include "VirtualMachine.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

VirtualMachine::VirtualMachine(const string& programFile,
                               const string& inputDataFile)
    : pc(0), s(-1), useFileInput(false) {

    if (!inputDataFile.empty()) {  // Entrada via arquivo ou stdin
        inputStream.open(inputDataFile);
        if (inputStream)
            useFileInput = true;
    }
    loadProgram(programFile);
}

void VirtualMachine::loadProgram(const string& file) {
    ifstream in(file);
    if (!in) {
        cout << "Erro ao abrir codigo.objeto\n";
        exit(1);
    }
    string line;
    while (getline(in, line))
        program.push_back(line);  // Uma instrucao por linha
}

void VirtualMachine::run() {
    while (pc < (int)program.size()) {
        string line = program[pc];
        string op;
        stringstream ss(line);
        ss >> op;

        if (op == "INPP") pc++;   // Inicio do programa (no-op)

        else if (op == "PARA") break;  // Fim

        else if (op == "ALME") {  // Aloca espaco na pilha
            int n; ss >> n;
            for (int i = 0; i < n; i++) {
                D.push_back(0.0);
                s++;
            }
            pc++;
        }

        else if (op == "CRCT") {  // Constante
            double v; ss >> v;
            D.push_back(v);
            s++; pc++;
        }

        else if (op == "CRVL") {  // Cria valor (carrega var)
            int addr; ss >> addr;
            D.push_back(D[addr]);
            s++; pc++;
        }

        else if (op == "ARMZ") {  // Armazena no endereco
            int addr; ss >> addr;
            D[addr] = D[s];
            D.pop_back();
            s--; pc++;
        }

        else if (op == "SOMA") {
            D[s-1] += D[s];
            D.pop_back(); s--; pc++;
        }

        else if (op == "SUBT") {
            D[s-1] -= D[s];
            D.pop_back(); s--; pc++;
        }

        else if (op == "MULT") {
            D[s-1] *= D[s];
            D.pop_back(); s--; pc++;
        }

        else if (op == "DIVI") {
            D[s-1] /= D[s];
            D.pop_back(); s--; pc++;
        }

        else if (op == "CPMA") { D[s-1] = D[s-1] >  D[s]; D.pop_back(); s--; pc++; }
        else if (op == "CPME") { D[s-1] = D[s-1] <  D[s]; D.pop_back(); s--; pc++; }
        else if (op == "CMAI") { D[s-1] = D[s-1] >= D[s]; D.pop_back(); s--; pc++; }
        else if (op == "CPMI") { D[s-1] = D[s-1] <= D[s]; D.pop_back(); s--; pc++; }
        else if (op == "CPIG") { D[s-1] = D[s-1] == D[s]; D.pop_back(); s--; pc++; }
        else if (op == "CDES") { D[s-1] = D[s-1] != D[s]; D.pop_back(); s--; pc++; }

        else if (op == "DSVI") {  // Desvio incondicional
            int p; ss >> p;
            pc = p;
        }

        else if (op == "DSVF") {  // Desvio se falso (fim do topo = 0)
            int p; ss >> p;
            if (D[s] == 0) pc = p;
            else pc++;
            D.pop_back(); s--;
        }

        else if (op == "PUSHER") {  // Salva endereco de retorno
            int ret; ss >> ret;
            P.push_back(ret);
            pc++;
        }

        else if (op == "CHPR") {  // Chama procedimento
            int p; ss >> p;
            pc = p;
        }

        else if (op == "RTPR") {  // Retorno de procedimento
            pc = P.back();
            P.pop_back();
        }

        else if (op == "PARAM") {  // Passa parametro por valor
            int n; ss >> n;
            D.push_back(D[n]);
            s++; pc++;
        }

        else if (op == "DESM") {  // Desempilha (limpa params)
            int n; ss >> n;
            for (int i = 0; i < n; i++) {
                D.pop_back(); s--;
            }
            pc++;
        }

        else if (op == "IMPR") {  // Imprime topo da pilha
            cout << D[s] << endl;
            D.pop_back(); s--; pc++;
        }

        else if (op == "LEIT") {  // Le valor (arquivo ou stdin)
            double v;
            if (useFileInput) {
                inputStream >> v;
            } else {
                cin >> v;
            }
            D.push_back(v);
            s++; pc++;
        }

        else {
            cout << "Instrucao desconhecida: " << op << endl;
            exit(1);
        }
    }
}
