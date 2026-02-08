/* compiler_main.cpp - Ponto de entrada do compilador LALG */
#include "Lexer.h"
#include "Parser.h"
#include <string>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
static std::string getProjectRoot() {  // Obtem diretorio do executavel
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    std::string s(path);
    size_t last = s.find_last_of("/\\");
    if (last != std::string::npos) s = s.substr(0, last);
    last = s.find_last_of("/\\");
    if (last != std::string::npos) s = s.substr(0, last);
    return s;
}
#else
#include <unistd.h>
#include <limits.h>
static std::string getProjectRoot() {
    char path[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", path, PATH_MAX - 1);
    if (len <= 0) return ".";
    path[len] = '\0';
    std::string s(path);
    size_t last = s.find_last_of('/');
    if (last != std::string::npos) s = s.substr(0, last);
    last = s.find_last_of('/');
    if (last != std::string::npos) s = s.substr(0, last);
    return s;
}
#endif

int main(int argc, char* argv[]) {
    std::string root = getProjectRoot();
    std::string inputFile = root + "/input/teste.txt";    // Padrao
    std::string outputFile = root + "/bin/codigo.objeto.txt";
    if (argc > 1) inputFile = argv[1];
    if (argc > 2) outputFile = argv[2];

    Lexer lexer(inputFile);
    Parser parser(lexer, outputFile);
    parser.parse();

    return 0;
}
