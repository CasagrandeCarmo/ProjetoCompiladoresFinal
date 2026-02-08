/* Lexer.cpp - Analisador Lexico: converte codigo fonte em tokens */
#include "Lexer.h"
#include <cctype>
#include <iostream>

using namespace std;

Lexer::Lexer(const string& filename) : atLineStart(true) {
    file.open(filename);           // Abre o arquivo de entrada
    if (!file) {
        cerr << "Erro ao abrir arquivo\n";
        exit(1);
    }
    indentStack.push(0);           // Nivel base de indentacao (zero espacos)
    advance();                     // Le o primeiro caractere
}

void Lexer::advance() {
    if (!file.get(currentChar))    // Avanca um caractere; se falhar, fim do arquivo
        currentChar = '\0';
}

void Lexer::skipWhitespace() {
    while (currentChar == ' ' || currentChar == '\t')
        advance();
}

void Lexer::skipComment() {        // Ignora comentarios """ ... """
    while (currentChar != '\0') {
        if (currentChar == '"') {
            advance();
            if (currentChar == '"') {
                advance();
                if (currentChar == '"') {
                    advance();
                    return;
                }
            }
        }
        advance();
    }
}

Token Lexer::identifier() {        // Reconhece identificadores e palavras reservadas
    string s;
    while (isalnum(currentChar) || currentChar == '_') {
        s += currentChar;
        advance();
    }
    // Verifica se e palavra reservada
    if (s == "def")   return {TOKEN_DEF, s};
    if (s == "if")    return {TOKEN_IF, s};
    if (s == "else")  return {TOKEN_ELSE, s};
    if (s == "while") return {TOKEN_WHILE, s};
    if (s == "print") return {TOKEN_PRINT, s};
    if (s == "input" || s == "read") return {TOKEN_INPUT, s};

    return {TOKEN_IDENT, s};
}

Token Lexer::number() {            // Reconhece numeros inteiros e reais
    string s;
    while (isdigit(currentChar) || currentChar == '.') {
        s += currentChar;
        advance();
    }
    return {TOKEN_NUMBER, s};
}

Token Lexer::symbol() {            // Reconhece simbolos e operadores de 1 ou 2 caracteres
    char c = currentChar;
    advance();

    switch (c) {
        case '+': return {TOKEN_PLUS, "+"};
        case '-': return {TOKEN_MINUS, "-"};
        case '*': return {TOKEN_MULT, "*"};
        case '/': return {TOKEN_DIV, "/"};
        case '(': return {TOKEN_LPAREN, "("};
        case ')': return {TOKEN_RPAREN, ")"};
        case ':': return {TOKEN_COLON, ":"};
        case ',': return {TOKEN_COMMA, ","};

        case '=':
            if (currentChar == '=') {
                advance();
                return {TOKEN_EQ, "=="};
            }
            return {TOKEN_ASSIGN, "="};

        case '>':
            if (currentChar == '=') {
                advance();
                return {TOKEN_GE, ">="};
            }
            return {TOKEN_GT, ">"};

        case '<':
            if (currentChar == '=') {
                advance();
                return {TOKEN_LE, "<="};
            }
            return {TOKEN_LT, "<"};

        case '!':
            if (currentChar == '=') {
                advance();
                return {TOKEN_NE, "!="};
            }
    }
    return {TOKEN_ERROR, string(1, c)};
}

Token Lexer::getNextToken() {      // Retorna o proximo token do codigo fonte

    if (!pending.empty()) {        // Se ha tokens ja gerados (ex: DEDENTs), retorna primeiro
        Token t = pending.front();
        pending.pop();
        return t;
    }

    if (currentChar == '\n') {     // Detecta quebra de linha
        advance();
        atLineStart = true;
        return {TOKEN_NEWLINE, "\\n"};
    }

    if (atLineStart) {             // LALG usa indentacao para blocos (estilo Python)
        int spaces = 0;
        while (currentChar == ' ') {
            spaces++;
            advance();
        }
        atLineStart = false;

        if (spaces > indentStack.top()) {  // Aumentou indentacao = novo bloco
            indentStack.push(spaces);
            return {TOKEN_INDENT, "INDENT"};
        }

        while (spaces < indentStack.top()) {  // Diminuiu = fim de bloco(s)
            indentStack.pop();
            pending.push({TOKEN_DEDENT, "DEDENT"});
        }

        if (!pending.empty())
            return getNextToken();
    }

    skipWhitespace();

    /* ===== COMENTÁRIO """ ... """ ===== */
    if (currentChar == '"') {
        advance();
        if (currentChar == '"') {
            advance();
            if (currentChar == '"') {
                advance();
                skipComment();
                return getNextToken();
            }
        }
    }

    if (isalpha(currentChar))
        return identifier();

    if (isdigit(currentChar))
        return number();

    if (currentChar == '\0') {     // Fim do arquivo: gera DEDENTs pendentes e EOF
        while (indentStack.top() > 0) {
            indentStack.pop();
            pending.push({TOKEN_DEDENT, "DEDENT"});
        }
        if (!pending.empty())
            return getNextToken();

        return {TOKEN_EOF, "EOF"};
    }

    return symbol();
}
