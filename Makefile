# Makefile para o Gerenciador de Arquivos

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRC_DIR = src
OUTPUT_DIR = output

# Criar diretório de saída se não existir
$(OUTPUT_DIR):
	mkdir -p $(OUTPUT_DIR)

# Alvos principais
all: $(OUTPUT_DIR)/main $(OUTPUT_DIR)/test_main

# Compilar programa principal (main + biblioteca)
$(OUTPUT_DIR)/main: $(SRC_DIR)/main.c $(SRC_DIR)/gerenciador_core.c | $(OUTPUT_DIR)
	$(CC) $(CFLAGS) -o $(OUTPUT_DIR)/main $(SRC_DIR)/main.c $(SRC_DIR)/gerenciador_core.c

# Compilar testes usando a biblioteca real (RECOMENDADO)
$(OUTPUT_DIR)/test_main: $(SRC_DIR)/test_main.c $(SRC_DIR)/gerenciador_core.c | $(OUTPUT_DIR)
	$(CC) $(CFLAGS) -o $(OUTPUT_DIR)/test_main $(SRC_DIR)/test_main.c $(SRC_DIR)/gerenciador_core.c

# Manter compatibilidade com testes independentes (LEGADO)
$(OUTPUT_DIR)/test_completo: $(SRC_DIR)/test_completo.c | $(OUTPUT_DIR)
	$(CC) $(CFLAGS) -o $(OUTPUT_DIR)/test_completo $(SRC_DIR)/test_completo.c

# Executar programa principal
run: $(OUTPUT_DIR)/main
	./$(OUTPUT_DIR)/main

# Executar testes da biblioteca (RECOMENDADO)
test: $(OUTPUT_DIR)/test_main
	./$(OUTPUT_DIR)/test_main

# Executar testes independentes (LEGADO)
test-completo: $(OUTPUT_DIR)/test_completo
	./$(OUTPUT_DIR)/test_completo

# Compilação específica para Windows
windows: | $(OUTPUT_DIR)
	$(CC) $(CFLAGS) -o $(OUTPUT_DIR)/main.exe $(SRC_DIR)/main.c $(SRC_DIR)/gerenciador_core.c
	$(CC) $(CFLAGS) -o $(OUTPUT_DIR)/test_main.exe $(SRC_DIR)/test_main.c $(SRC_DIR)/gerenciador_core.c
	$(CC) $(CFLAGS) -o $(OUTPUT_DIR)/test_completo.exe $(SRC_DIR)/test_completo.c

# Executar no Windows
run-windows: $(OUTPUT_DIR)/main.exe
	$(OUTPUT_DIR)/main.exe

# Executar testes da biblioteca no Windows (RECOMENDADO)
test-windows: $(OUTPUT_DIR)/test_main.exe
	$(OUTPUT_DIR)/test_main.exe

# Executar testes independentes no Windows (LEGADO)
test-completo-windows: $(OUTPUT_DIR)/test_completo.exe
	$(OUTPUT_DIR)/test_completo.exe

# Limpeza
clean:
	rm -f $(OUTPUT_DIR)/*

# Alvos que não são arquivos
.PHONY: all run test test-completo windows run-windows test-windows test-completo-windows clean