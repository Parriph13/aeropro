#!/bin/bash

# Este script cria a estrutura de diretórios e os arquivos iniciais do projeto.

PROJECT_NAME="airportPRO"

# --- 1. Cria a estrutura de diretórios ---
# Usa o comando 'mkdir -p' para garantir que os diretórios existam
echo "Criando estrutura de diretórios para '$PROJECT_NAME'..."
mkdir -p "$PROJECT_NAME"/{src,include/"$PROJECT_NAME",build,bin}

# --- 2. Cria o Makefile ---
# O Makefile original tinha um erro na regra de linkagem e precisa de
# um pequeno ajuste na declaração de variáveis para melhor clareza.
echo "Criando Makefile..."
cat << 'EOF' > "$PROJECT_NAME"/Makefile
# Variáveis de Configuração
CC = gcc
# Adicionando a flag de Debug e corrigindo a referência ao diretório de inclusão
CFLAGS = -Wall -Wextra -g -I$(INC_DIR)

TARGET = main
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin

# Encontra todos os arquivos .c no diretório src
SRCS = $(wildcard $(SRC_DIR)/*.c)
# Cria os nomes dos arquivos .o no diretório build
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

# Regras
.PHONY: all clean setup

all: setup $(BIN_DIR)/$(TARGET)

# Cria o executável (Linkagem)
$(BIN_DIR)/$(TARGET): $(OBJS)
	@echo "Linkando $@"
	# Correção: O símbolo '^' representa todas as dependências (os arquivos .o)
	# O símbolo '$@' representa o alvo (o executável)
	$(CC) -o $@ $^

# Compila os arquivos .c em arquivos .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "Compilando $<..."
	@mkdir -p $(BUILD_DIR)
	# Adiciona $(CFLAGS) para usar as flags de compilação
	$(CC) $(CFLAGS) -c $< -o $@

# Cria os diretórios necessários (para garantir)
setup:
	@mkdir -p $(BIN_DIR)
	@mkdir -p $(BUILD_DIR)

# Limpa os arquivos gerados
clean:
	@echo "Limpando arquivos gerados..."
	@rm -rf $(BUILD_DIR) $(BIN_DIR)

# Comando auxiliar para rodar
run: all
	@echo "Executando $@"
	./$(BIN_DIR)/$(TARGET)
EOF

# --- 3. Cria o arquivo main.c ---
echo "Criando src/main.c..."
cat << 'EOF' > "$PROJECT_NAME"/src/main.c
#include <stdio.h>

int main() {
    printf("Olá, mundo!\n");
    return 0;
}
EOF

# --- 4. Cria o arquivo README.md ---
echo "Criando README.md..."
echo "# $PROJECT_NAME" > "$PROJECT_NAME"/README.md

echo "================================================="
echo "Estrutura do projeto '$PROJECT_NAME' criada com sucesso."
echo "Para compilar, navegue até a pasta '$PROJECT_NAME' e execute: make"
echo "Para executar, use: make run"
echo "================================================="
