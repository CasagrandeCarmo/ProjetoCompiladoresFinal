/* Parser.h - Analisador Sintatico: reconhece gramatica e orquestra semantica/codigo */
#ifndef PARSER_H
#define PARSER_H

#include "Lexer.h"
#include "SemanticAnalyzer.h"
#include "SymbolTable.h"
#include "CodeGenerator.h"
#include <string>
#include <utility>
#include <vector>

class Parser {
    std::vector<std::pair<int, std::string>> functionSkipJumps;  // Backpatch de DSVI para main
public:
    Parser(Lexer& lexer, const std::string& outputFile = "codigo.objeto");
    void parse();

private:
    Lexer& lexer;
    Token currentToken;
    std::string outputFile;

    SymbolTable symbolTable;
    SemanticAnalyzer semantic;
    CodeGenerator gen;

    void advance();
    void eat(TokenType type);
    void skipNewlines();
    void error(const std::string& msg);

    void programa();
    void corpo();

    void dc();
    void dc_v();
    void dc_f();
    void mais_dc();

    void comandos();
    void comando();
    void bloco();
    void pfalsa();

    std::string expressao();
    std::string termo();
    std::string fator();
    std::string outros_termos(std::string tipo);
    std::string mais_fatores(std::string tipo);

    void consumeExpressao();

    void argumentos(std::vector<int>& addrs);  
    void lista_arg(const std::string& fname);

    void condicao();
    void relacao();
};

#endif
