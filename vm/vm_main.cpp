/* vm_main.cpp - Ponto de entrada da Maquina Virtual */
#include "VirtualMachine.h"
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
static std::string getProjectRoot() {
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
    std::string programFile = root + "/bin/codigo.objeto.txt";  // Padrao
    std::string inputDataFile = root + "/input/entrada.txt";
    if (argc > 1) programFile = argv[1];
    if (argc > 2) inputDataFile = argv[2];

    VirtualMachine vm(programFile, inputDataFile);
    vm.run();

    return 0;
}
