/* Lexer.h - Analisador Lexico: define tipos de token e classe Lexer */
#ifndef LEXER_H
#define LEXER_H
#include <string>
#include <fstream>
#include <stack>
#include <queue>

enum TokenType {   // Tipos de token da linguagem LALG

    TOKEN_IDENT,    // Identificadores
    TOKEN_NUMBER,   // Int e Real

    // Palavras reservadas
    TOKEN_DEF,      
    TOKEN_IF,       
    TOKEN_ELSE,     
    TOKEN_WHILE,    
    TOKEN_PRINT,    
    TOKEN_INPUT,

    // Operadores aritméticos
    TOKEN_PLUS, 
    TOKEN_MINUS,
    TOKEN_MULT, 
    TOKEN_DIV,  

    // Operadores atribuição
    TOKEN_ASSIGN,   // '=' 
    TOKEN_EQ,       // '=='
    TOKEN_NE,       // '!=' 
    TOKEN_GE,       // '>=' 
    TOKEN_LE,       // '<=' 
    TOKEN_GT,       // '>'
    TOKEN_LT,       // '<'

    // Símbolos de estrutura
    TOKEN_LPAREN,   
    TOKEN_RPAREN,   
    TOKEN_COLON,    // ':'
    TOKEN_COMMA,    // ','
    TOKEN_NEWLINE,  // Quebra de linha
    TOKEN_INDENT,   // Indentação
    TOKEN_DEDENT,   // Fim Indentação


    TOKEN_EOF,
    TOKEN_ERROR
};

struct Token {
    TokenType type;       // Tipo do token
    std::string lexeme;   // Texto original no codigo fonte
};

class Lexer {             // Converte codigo fonte em sequencia de tokens
public:
    
// Construtor:
    Lexer(const std::string& filename); // Recebe o nome do arquivo e abre

    Token getNextToken(); // Retorna o próximo token válido.

private:

    std::ifstream file;   // Arquivo sendo lido
    char currentChar; // Caractere atual pra analisar
    bool atLineStart; // Vê se está no início de uma nova linha e detecta indentação válida.
    std::stack<int> indentStack; // Pilha pra armazenar os níveis de indentação.
    std::queue<Token> pending; // Vê quantos tokens ainda faltam pra ser analisados. Usada quando uma única linha gera múltiplos DEDENTs.

    void advance();
    void skipWhitespace();
    void skipComment();
    Token identifier();
    Token number();
    Token symbol();
};

#endif
