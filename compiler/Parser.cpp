/* Parser.cpp - Implementacao do Analisador Sintatico (descida recursiva) */
#include "Parser.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Parser::Parser(Lexer& l, const string& outFile)
    : lexer(l), outputFile(outFile), semantic(symbolTable) {
    currentToken = lexer.getNextToken();  // Carrega primeiro token
}

/* ===== UTILIDADES ===== */

void Parser::advance() {
    currentToken = lexer.getNextToken();  // Consome e avanca
}

void Parser::eat(TokenType type) {
    if (currentToken.type == type)
        advance();
    else
        error("token inesperado");
}

void Parser::skipNewlines() {
    while (currentToken.type == TOKEN_NEWLINE)
        advance();
}

void Parser::error(const string& msg) {
    cout << "Erro sintatico: " << msg
         << " -> '" << currentToken.lexeme << "'\n";
    exit(1);
}

/* ===== PROGRAMA ===== */

void Parser::parse() {
    gen.emit("INPP");
    programa();
    gen.emit("PARA");
    gen.save(outputFile);
    cout << "Analise concluida com sucesso!\n";
}

void Parser::programa() {
    corpo();
}

void Parser::corpo() {
    skipNewlines();
    dc();
    int mainStart = gen.getNextInstr();
    for (auto& p : functionSkipJumps)
        gen.backpatch(p.first, mainStart, " #funcao " + p.second);
    comandos();
}

void Parser::bloco() {
    eat(TOKEN_NEWLINE);
    eat(TOKEN_INDENT);
    comandos();
    eat(TOKEN_DEDENT);
}

/* ===== DECLARAÇÕES ===== */

void Parser::dc() {
    skipNewlines();
    if (currentToken.type == TOKEN_DEF) {
        dc_f();
        mais_dc();
    } else if (currentToken.type == TOKEN_IDENT) {
        dc_v();
        mais_dc();
    }
}

void Parser::mais_dc() {
    skipNewlines();
    if (currentToken.type == TOKEN_DEF || currentToken.type == TOKEN_IDENT)
        dc();
}

/*
 * Declaração de variável global
 * REGRA DO PROFESSOR:
 * - apenas ALME
 * - NÃO avalia expressão
 * - NÃO gera ARMZ
 */
void Parser::dc_v() {
    string name = currentToken.lexeme;
    eat(TOKEN_IDENT);
    eat(TOKEN_ASSIGN);

    if (!symbolTable.existsVariable(name)) {
        semantic.declareVariable(name, "real");
        gen.emit("ALME 1");
    }

    consumeExpressao();
}

/*
 * Declaração de função
 */
void Parser::dc_f() {
    eat(TOKEN_DEF);
    string fname = currentToken.lexeme;
    eat(TOKEN_IDENT);

    int jump = gen.getNextInstr();
    gen.emit("DSVI");
    functionSkipJumps.push_back({jump, fname});

    int start = gen.getNextInstr();

    symbolTable.enterFunctionScope();

    /* parâmetros */
    eat(TOKEN_LPAREN);
    int nparams = 0;
    if (currentToken.type == TOKEN_IDENT) {
        semantic.declareVariable(currentToken.lexeme, "real");
        eat(TOKEN_IDENT);
        nparams++;
        while (currentToken.type == TOKEN_COMMA) {
            eat(TOKEN_COMMA);
            semantic.declareVariable(currentToken.lexeme, "real");
            eat(TOKEN_IDENT);
            nparams++;
        }
    }
    eat(TOKEN_RPAREN);

    symbolTable.addProcedure(fname, start, nparams);

    eat(TOKEN_COLON);
    bloco();

    gen.emit("DESM " + to_string(symbolTable.getScopeSize()));
    gen.emit("RTPR");

    symbolTable.exitScope();
}

/* ===== COMANDOS ===== */

void Parser::comandos() {
    skipNewlines();
    while (currentToken.type == TOKEN_IDENT ||
           currentToken.type == TOKEN_PRINT ||
           currentToken.type == TOKEN_IF ||
           currentToken.type == TOKEN_WHILE) {
        comando();
        skipNewlines();
    }
}

void Parser::comando() {

    /* ===== IDENT: ATRIBUIÇÃO OU CHAMADA ===== */
    if (currentToken.type == TOKEN_IDENT) {
        string name = currentToken.lexeme;
        eat(TOKEN_IDENT);

        /* ATRIBUIÇÃO */
        if (currentToken.type == TOKEN_ASSIGN) {
            eat(TOKEN_ASSIGN);

            bool isNew = !symbolTable.existsInCurrentScope(name);
            if (isNew) {
                semantic.declareVariable(name, "real");
                gen.emit("ALME 1");
            }

            if (isNew) {
                consumeExpressao();
            } else {
                expressao();
                gen.emit("ARMZ " +
                    to_string(symbolTable.getVariable(name).end_rel));
            }
        }

        /* CHAMADA DE FUNÇÃO */
        else if (currentToken.type == TOKEN_LPAREN) {
            lista_arg(name);
        }

        else {
            error("atribuicao ou chamada esperada");
        }
    }

    /* ===== PRINT ===== */
    else if (currentToken.type == TOKEN_PRINT) {
        eat(TOKEN_PRINT);
        eat(TOKEN_LPAREN);
        expressao();
        gen.emit("IMPR");
        eat(TOKEN_RPAREN);
    }

    /* ===== IF ===== */
    else if (currentToken.type == TOKEN_IF) {
        eat(TOKEN_IF);
        condicao();
        int p = gen.getNextInstr();
        gen.emit("DSVF");
        eat(TOKEN_COLON);
        bloco();

        if (currentToken.type == TOKEN_ELSE) {
            int j = gen.getNextInstr();
            gen.emit("DSVI");
            gen.backpatch(p, gen.getNextInstr());
            eat(TOKEN_ELSE);
            eat(TOKEN_COLON);
            bloco();
            gen.backpatch(j, gen.getNextInstr());
        } else {
            gen.backpatch(p, gen.getNextInstr());
        }
    }

    /* ===== WHILE ===== */
    else if (currentToken.type == TOKEN_WHILE) {
        eat(TOKEN_WHILE);
        int start = gen.getNextInstr();
        condicao();
        int p = gen.getNextInstr();
        gen.emit("DSVF");
        eat(TOKEN_COLON);
        bloco();
        gen.emit("DSVI " + to_string(start));
        gen.backpatch(p, gen.getNextInstr());
    }
}

/* ===== CHAMADA DE FUNÇÃO ===== */

void Parser::lista_arg(const string& fname) {
    eat(TOKEN_LPAREN);

    vector<int> addrs;
    if (currentToken.type != TOKEN_RPAREN)
        argumentos(addrs);

    eat(TOKEN_RPAREN);

    auto p = symbolTable.getProcedure(fname);

    gen.emit("PUSHER " +
        to_string(gen.getNextInstr() + addrs.size() + 2));

    for (int addr : addrs)
        gen.emit("PARAM " + to_string(addr));

    gen.emit("CHPR " + to_string(p.prim_instr));
}

void Parser::argumentos(vector<int>& addrs) {
    string name = currentToken.lexeme;
    eat(TOKEN_IDENT);
    addrs.push_back(symbolTable.getVariable(name).end_rel);

    if (currentToken.type == TOKEN_COMMA) {
        eat(TOKEN_COMMA);
        argumentos(addrs);
    }
}

/* ===== CONSUMO SEM CÓDIGO (declarações) ===== */

void Parser::consumeExpressao() {
    if (currentToken.type == TOKEN_INPUT) {
        eat(TOKEN_INPUT);
        eat(TOKEN_LPAREN);
        eat(TOKEN_RPAREN);
        return;
    }
    /* fator */
    if (currentToken.type == TOKEN_NUMBER) {
        eat(TOKEN_NUMBER);
    } else if (currentToken.type == TOKEN_IDENT) {
        eat(TOKEN_IDENT);
    } else if (currentToken.type == TOKEN_LPAREN) {
        eat(TOKEN_LPAREN);
        consumeExpressao();
        eat(TOKEN_RPAREN);
    } else {
        return;
    }
    /* mais_fatores */
    while (currentToken.type == TOKEN_MULT || currentToken.type == TOKEN_DIV) {
        advance();
        if (currentToken.type == TOKEN_NUMBER) eat(TOKEN_NUMBER);
        else if (currentToken.type == TOKEN_IDENT) eat(TOKEN_IDENT);
        else if (currentToken.type == TOKEN_LPAREN) {
            eat(TOKEN_LPAREN);
            consumeExpressao();
            eat(TOKEN_RPAREN);
        }
    }
    /* outros_termos */
    while (currentToken.type == TOKEN_PLUS || currentToken.type == TOKEN_MINUS) {
        advance();
        if (currentToken.type == TOKEN_NUMBER) eat(TOKEN_NUMBER);
        else if (currentToken.type == TOKEN_IDENT) eat(TOKEN_IDENT);
        else if (currentToken.type == TOKEN_LPAREN) {
            eat(TOKEN_LPAREN);
            consumeExpressao();
            eat(TOKEN_RPAREN);
        }
        while (currentToken.type == TOKEN_MULT || currentToken.type == TOKEN_DIV) {
            advance();
            if (currentToken.type == TOKEN_NUMBER) eat(TOKEN_NUMBER);
            else if (currentToken.type == TOKEN_IDENT) eat(TOKEN_IDENT);
            else if (currentToken.type == TOKEN_LPAREN) {
                eat(TOKEN_LPAREN);
                consumeExpressao();
                eat(TOKEN_RPAREN);
            }
        }
    }
}

/* ===== EXPRESSÕES ===== */

string Parser::expressao() {
    if (currentToken.type == TOKEN_INPUT) {
        eat(TOKEN_INPUT);
        eat(TOKEN_LPAREN);
        eat(TOKEN_RPAREN);
        gen.emit("LEIT");
        return "real";
    }
    string t = termo();
    return outros_termos(t);
}

string Parser::outros_termos(string tipo) {
    while (currentToken.type == TOKEN_PLUS ||
           currentToken.type == TOKEN_MINUS) {
        string op = currentToken.lexeme;
        advance();
        termo();
        gen.emit(op == "+" ? "SOMA" : "SUBT");
    }
    return tipo;
}

string Parser::termo() {
    string t = fator();
    return mais_fatores(t);
}

string Parser::mais_fatores(string tipo) {
    while (currentToken.type == TOKEN_MULT ||
           currentToken.type == TOKEN_DIV) {
        string op = currentToken.lexeme;
        advance();
        fator();
        gen.emit(op == "*" ? "MULT" : "DIVI");
    }
    return tipo;
}

string Parser::fator() {
    if (currentToken.type == TOKEN_NUMBER) {
        std::string lex = currentToken.lexeme;
        if (lex.find('.') != std::string::npos) {
            size_t dot = lex.find('.');
            std::string dec = lex.substr(dot + 1);
            if (dec.find_first_not_of('0') == std::string::npos)
                lex = lex.substr(0, dot);
        }
        gen.emit("CRCT " + lex);
        eat(TOKEN_NUMBER);
        return "real";
    }
    if (currentToken.type == TOKEN_IDENT) {
        gen.emit("CRVL " +
            to_string(symbolTable.getVariable(currentToken.lexeme).end_rel));
        eat(TOKEN_IDENT);
        return "real";
    }
    if (currentToken.type == TOKEN_LPAREN) {
        eat(TOKEN_LPAREN);
        expressao();
        eat(TOKEN_RPAREN);
        return "real";
    }
    error("fator invalido");
    return "";
}

/* ===== CONDIÇÃO ===== */

void Parser::condicao() {
    expressao();
    TokenType op = currentToken.type;
    relacao();
    expressao();

    switch (op) {
        case TOKEN_GT: gen.emit("CPMA"); break;
        case TOKEN_LT: gen.emit("CPME"); break;
        case TOKEN_GE: gen.emit("CMAI"); break;
        case TOKEN_LE: gen.emit("CPMI"); break;
        case TOKEN_EQ: gen.emit("CPIG"); break;
        case TOKEN_NE: gen.emit("CDES"); break;
        default: error("operador relacional esperado");
    }
}

void Parser::relacao() {
    advance();
}