# Compilador LALG

Compilador em C++ para a linguagem **LALG**, estilo Python, que gera código para a **Máquina Hipo** (MaqHipo). O projeto inclui o compilador e uma máquina virtual que executa o código objeto.

## Requisitos

- **Padrão C++**: C++11 ou superior
- **Compilador**: GCC (g++)
- **Dependências**: Apenas a biblioteca padrão do C++

### O que instalar

 **Windows** : [MinGW-w64](https://www.mingw-w64.org/) ou [MSYS2](https://www.msys2.org/) com pacote `mingw-w64-ucrt-x86_64-gcc`; 

Certifique-se de que `g++` está no `PATH`. Verifique com: `g++ --version`

## Estrutura do Projeto

```
Compilador/
├── compiler/              # Diretório Compilador
│   ├── Lexer.cpp/.h       # Analisador léxico
│   ├── Parser.cpp/.h      # Analisador sintático
│   ├── SymbolTable.cpp/.h # Tabela de símbolos
│   ├── SemanticAnalyzer   # Analisador semântico
│   ├── CodeGenerator      # Gerador de código
│   └── compiler_main.cpp  # Entrada do compilador
├── vm/                    # Diretório Máquina virtual
│   ├── VirtualMachine.cpp/.h
│   └── vm_main.cpp
├── input/
│   └── teste.txt         # Código fonte LALG
├── bin/
│   ├── codigo.objeto.txt # Código objeto gerado
│   ├── vm.exe            # Executável Máquina Virtual
│   └── compilador.exe    # Executável Compilador
```

## O que cada arquivo faz

### compiler/

- **Lexer.cpp** / **Lexer.h** — Analisador léxico. Lê o código fonte caractere a caractere e produz uma sequência de tokens (identificadores, números, palavras-chave, símbolos). Trata indentação (INDENT/DEDENT), comentários `"""` e reconhece `def`, `if`, `else`, `while`, `print`, `input`, etc.
- **Parser.cpp** / **Parser.h** — Analisador sintático. Reconhece a gramática da LALG por descida recursiva, consome os tokens do Lexer e coordena análise semântica e geração de código. Implementa as regras para declarações, comandos, expressões e chamadas de função.
- **SymbolTable.cpp** / **SymbolTable.h** — Tabela de símbolos. Mantém os escopos (global e funções), armazena variáveis (tipo e endereço na pilha) e procedimentos (primeira instrução, número de parâmetros). Usada para resolver nomes e gerar endereços.
- **SemanticAnalyzer.cpp** / **SemanticAnalyzer.h** — Analisador semântico. Verifica regras de tipos: declaração de variáveis, uso correto em expressões, atribuições e comparações. Garante que operações sejam aplicadas a tipos compatíveis.
- **CodeGenerator.cpp** / **CodeGenerator.h** — Gerador de código. Emite instruções da MaqHipo (ALME, CRCT, CRVL, ARMZ, SOMA, DSVF, CHPR, etc.) conforme o Parser analisa o programa. Faz backpatch de desvios (DSVI, DSVF) para preencher endereços após conhecer os destinos.
- **compiler_main.cpp** — Ponto de entrada do compilador. Resolve os caminhos de entrada/saída (padrão ou por argumentos), cria o Lexer, o Parser e chama `parse()` para gerar o código objeto.

### vm/

- **VirtualMachine.cpp** / **VirtualMachine.h** — Máquina virtual MaqHipo. Carrega o código objeto (uma instrução por linha), mantém a pilha de dados `D`, a pilha de retorno `P` e o contador de programa `PC`. Interpreta cada instrução (ALME, CRVL, ARMZ, SOMA, DSVF, CHPR, IMPR, LEIT, etc.) e produz a saída do programa.
- **vm_main.cpp** — Ponto de entrada da VM. Define os arquivos de programa e de entrada (padrão ou por argumentos), instancia a VirtualMachine e chama `run()`.

## Como Compilar

### Compilador

**Windows (PowerShell/CMD):**
```bash
g++ -o bin/compilador.exe compiler/Lexer.cpp compiler/Parser.cpp compiler/SymbolTable.cpp compiler/SemanticAnalyzer.cpp compiler/CodeGenerator.cpp compiler/compiler_main.cpp
```

### Máquina Virtual

**Windows:**
```bash
g++ -o bin/vm.exe vm/VirtualMachine.cpp vm/vm_main.cpp
```

## Como Executar

### 1. Compilar o código fonte LALG

O compilador lê o arquivo `input/teste.txt` por padrão e grava em `bin/codigo.objeto.txt`:

```bash
bin/compilador.exe
```

Ou especificando entrada e saída:
```bash
bin/compilador.exe input/teste.txt bin/codigo.objeto.txt
```

### 2. Executar o código na Máquina Virtual

A VM lê o código objeto e, opcionalmente, um arquivo de entrada (`input/entrada.txt`):

```bash
bin/vm.exe
```

Ou com argumentos:
```bash
bin/vm.exe bin/codigo.objeto.txt input/entrada.txt
```

## Fluxo de Execução

1. **Compilador**: `teste.txt` → Lexer → Parser → Semântica + Tabela de Símbolos → Gerador de Código → `codigo.objeto.txt`
2. **Máquina Virtual**: Carrega `codigo.objeto.txt`, executa instruções MaqHipo e produz a saída.

## Linguagem LALG

- **Comentários**: entre `"""`
- **Variáveis**: `ident = expressao` (globais) ou locais em blocos
- **Funções**: `def nome(params):` com indentação
- **Comandos**: `print(x)`, `if`, `else`, `while`, atribuição, chamada de função
- **Entrada**: `input()` ou `read()`
- **Operadores**: `+`, `-`, `*`, `/`, `==`, `!=`, `>=`, `<=`, `>`, `<`