#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

// Definir as mesmas constantes e estruturas do main.c
#define TAMGRANULO 3
#define TAMMEMORIA 30

typedef struct noSet *ptnoSet;
typedef struct noSet {
    int inicio, fim;
    ptnoSet prox;
} noSet;

typedef struct noArq *ptnoArq;
typedef struct noArq {
    char nome[13];
    int caracteres;
    ptnoSet setores;
    ptnoArq prox;
} noArq;

typedef char memoria[TAMMEMORIA][TAMGRANULO];

// Declarar protótipos das funções do main.c
void inicia(ptnoSet *Area, ptnoArq *Arq, memoria Memo);
int gravarArquivo(ptnoSet *Area, ptnoArq *Arq, memoria Memo, char nome[], char texto[]);
int deletarArquivo(ptnoSet *Area, ptnoArq *Arq, memoria Memo, char nome[]);
void apresentarArquivo(ptnoArq Arq, memoria Memo, char nome[]);
void mostraSetores(ptnoSet Area, const char *msg);
void mostraArquivos(ptnoArq Arq);
void mostraMemoria(memoria Memo);

// Variáveis globais para testes
int testes_executados = 0;
int testes_passou = 0;
int testes_falhou = 0;

// Estruturas para os testes
ptnoSet Area_teste;
ptnoArq Arq_teste;
memoria Memo_teste;

// Função para inicializar ambiente de teste
void setup_teste() {
    inicia(&Area_teste, &Arq_teste, Memo_teste);
}

// Função para imprimir resultado do teste
void imprimir_resultado_teste(const char* nome_teste, int passou, const char* detalhes) {
    testes_executados++;
    if (passou) {
        testes_passou++;
        printf("PASSOU: %s\n", nome_teste);
    } else {
        testes_falhou++;
        printf("FALHOU: %s - %s\n", nome_teste, detalhes);
    }
}

// Função auxiliar para verificar se arquivo existe
int arquivo_existe(ptnoArq Arq, const char* nome) {
    ptnoArq atual = Arq;
    while (atual) {
        if (strcmp(atual->nome, nome) == 0) {
            return 1;
        }
        atual = atual->prox;
    }
    return 0;
}

// Função auxiliar para contar arquivos
int contar_arquivos(ptnoArq Arq) {
    int contador = 0;
    ptnoArq atual = Arq;
    while (atual) {
        contador++;
        atual = atual->prox;
    }
    return contador;
}

// Função auxiliar para contar setores livres
int contar_setores_livres(ptnoSet Area) {
    int contador = 0;
    ptnoSet atual = Area;
    while (atual) {
        contador += (atual->fim - atual->inicio + 1);
        atual = atual->prox;
    }
    return contador;
}

// Função auxiliar para verificar conteúdo do arquivo
int verificar_conteudo_arquivo(ptnoArq Arq, memoria Memo, const char* nome, const char* conteudo_esperado) {
    ptnoArq atual = Arq;
    while (atual && strcmp(atual->nome, nome) != 0) {
        atual = atual->prox;
    }
    if (!atual) return 0;

    int charsRestantes = atual->caracteres;
    ptnoSet setor = atual->setores;
    int pos = 0;

    while (setor && charsRestantes > 0 && pos < strlen(conteudo_esperado)) {
        for (int i = setor->inicio; i <= setor->fim && charsRestantes > 0 && pos < strlen(conteudo_esperado); i++) {
            for (int j = 0; j < TAMGRANULO && charsRestantes > 0 && pos < strlen(conteudo_esperado); j++) {
                if (Memo[i][j] != conteudo_esperado[pos]) {
                    return 0;
                }
                charsRestantes--;
                pos++;
            }
        }
        setor = setor->prox;
    }
    
    return (pos == strlen(conteudo_esperado));
}

// =============== TESTES BÁSICOS ===============

void teste_inicializacao() {
    setup_teste();
    
    // Verificar se não há arquivos
    int passou = (Arq_teste == NULL);
    if (!passou) {
        imprimir_resultado_teste("Inicialização - Lista de arquivos vazia", 0, "Lista de arquivos não está vazia");
        return;
    }
    
    // Verificar se toda a memória está livre (setor 0 a 29)
    passou = (Area_teste != NULL && 
              Area_teste->inicio == 0 && 
              Area_teste->fim == TAMMEMORIA - 1 &&
              Area_teste->prox == NULL);
    
    if (passou) {
        imprimir_resultado_teste("Inicialização - Memória completamente livre", 1, "");
    } else {
        imprimir_resultado_teste("Inicialização - Memória completamente livre", 0, "Setores livres não estão corretos");
    }
}

void teste_gravar_arquivo_simples() {
    setup_teste();
    
    // Gravar arquivo pequeno
    int resultado = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "teste.txt", "ola");
    
    int passou = (resultado == 1 && 
                  arquivo_existe(Arq_teste, "teste.txt") &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "teste.txt", "ola"));
    
    if (passou) {
        imprimir_resultado_teste("Gravar arquivo simples", 1, "");
    } else {
        imprimir_resultado_teste("Gravar arquivo simples", 0, "Arquivo não foi gravado corretamente");
    }
}

void teste_gravar_multiplos_arquivos() {
    setup_teste();
    
    int resultado1 = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq1.txt", "primeiro");
    int resultado2 = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq2.txt", "segundo");
    int resultado3 = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq3.txt", "terceiro");
    
    int passou = (resultado1 == 1 && resultado2 == 1 && resultado3 == 1 &&
                  contar_arquivos(Arq_teste) == 3 &&
                  arquivo_existe(Arq_teste, "arq1.txt") &&
                  arquivo_existe(Arq_teste, "arq2.txt") &&
                  arquivo_existe(Arq_teste, "arq3.txt"));
    
    if (passou) {
        imprimir_resultado_teste("Gravar múltiplos arquivos", 1, "");
    } else {
        imprimir_resultado_teste("Gravar múltiplos arquivos", 0, "Nem todos os arquivos foram gravados");
    }
}

void teste_deletar_arquivo() {
    setup_teste();
    
    // Gravar e depois deletar
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "temp.txt", "temporario");
    int resultado = deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, "temp.txt");
    
    int passou = (resultado == 1 && 
                  !arquivo_existe(Arq_teste, "temp.txt") &&
                  contar_arquivos(Arq_teste) == 0);
    
    if (passou) {
        imprimir_resultado_teste("Deletar arquivo", 1, "");
    } else {
        imprimir_resultado_teste("Deletar arquivo", 0, "Arquivo não foi deletado corretamente");
    }
}

void teste_deletar_arquivo_inexistente() {
    setup_teste();
    
    int resultado = deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, "naoexiste.txt");
    
    int passou = (resultado == 0);
    
    if (passou) {
        imprimir_resultado_teste("Deletar arquivo inexistente", 1, "");
    } else {
        imprimir_resultado_teste("Deletar arquivo inexistente", 0, "Deveria retornar 0 para arquivo inexistente");
    }
}

// =============== TESTES AVANÇADOS ===============

void teste_espaco_insuficiente() {
    setup_teste();
    
    // Criar texto muito grande (maior que a capacidade total)
    char texto_grande[TAMMEMORIA * TAMGRANULO + 10];
    for (int i = 0; i < TAMMEMORIA * TAMGRANULO + 5; i++) {
        texto_grande[i] = 'A' + (i % 26);
    }
    texto_grande[TAMMEMORIA * TAMGRANULO + 5] = '\0';
    
    int resultado = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "grande.txt", texto_grande);
    
    int passou = (resultado == 0 && contar_arquivos(Arq_teste) == 0);
    
    if (passou) {
        imprimir_resultado_teste("Espaço insuficiente", 1, "");
    } else {
        imprimir_resultado_teste("Espaço insuficiente", 0, "Deveria retornar 0 quando não há espaço suficiente");
    }
}

void teste_fragmentacao() {
    setup_teste();
    
    // Gravar 3 arquivos
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq1.txt", "arquivo1");
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq2.txt", "arquivo2");
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq3.txt", "arquivo3");
    
    // Deletar o do meio
    deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq2.txt");
    
    // Gravar novo arquivo que deve ocupar o espaço liberado
    int resultado = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "novo.txt", "novo");
    
    int passou = (resultado == 1 && 
                  contar_arquivos(Arq_teste) == 3 &&
                  arquivo_existe(Arq_teste, "novo.txt") &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "novo.txt", "novo"));
    
    if (passou) {
        imprimir_resultado_teste("Fragmentação e reuso", 1, "");
    } else {
        imprimir_resultado_teste("Fragmentação e reuso", 0, "Não conseguiu reutilizar espaço fragmentado");
    }
}

void teste_arquivo_exato_um_setor() {
    setup_teste();
    
    // Criar texto que ocupa exatamente um setor (3 caracteres)
    int resultado = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "exato.txt", "123");
    
    int passou = (resultado == 1 && 
                  arquivo_existe(Arq_teste, "exato.txt") &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "exato.txt", "123"));
    
    if (passou) {
        imprimir_resultado_teste("Arquivo exato um setor", 1, "");
    } else {
        imprimir_resultado_teste("Arquivo exato um setor", 0, "Problema com arquivo de tamanho exato");
    }
}

void teste_arquivo_multiplos_setores() {
    setup_teste();
    
    // Criar texto que ocupa múltiplos setores (10 caracteres = 4 setores)
    int resultado = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "multi.txt", "1234567890");
    
    int passou = (resultado == 1 && 
                  arquivo_existe(Arq_teste, "multi.txt") &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "multi.txt", "1234567890"));
    
    if (passou) {
        imprimir_resultado_teste("Arquivo múltiplos setores", 1, "");
    } else {
        imprimir_resultado_teste("Arquivo múltiplos setores", 0, "Problema com arquivo que ocupa múltiplos setores");
    }
}

void teste_sequencial_gravar_deletar() {
    setup_teste();
    
    // Teste de estresse: gravar e deletar múltiplos arquivos
    int todos_ok = 1;
    
    for (int i = 0; i < 5; i++) {
        char nome[20], conteudo[50];
        sprintf(nome, "teste%d.txt", i);
        sprintf(conteudo, "conteudo do arquivo %d", i);
        
        int grav = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, nome, conteudo);
        if (!grav) {
            todos_ok = 0;
            break;
        }
        
        int del = deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, nome);
        if (!del) {
            todos_ok = 0;
            break;
        }
    }
    
    // Verificar se no final não há arquivos e toda memória está livre
    int passou = (todos_ok && 
                  contar_arquivos(Arq_teste) == 0 &&
                  contar_setores_livres(Area_teste) == TAMMEMORIA);
    
    if (passou) {
        imprimir_resultado_teste("Sequencial gravar/deletar", 1, "");
    } else {
        imprimir_resultado_teste("Sequencial gravar/deletar", 0, "Problema na sequência de operações");
    }
}

// =============== FUNÇÃO PRINCIPAL ===============

int main() {
    printf("=== TESTE DO GERENCIADOR DE ARQUIVOS ===\n\n");
    
    printf("Executando testes basicos...\n");
    teste_inicializacao();
    teste_gravar_arquivo_simples();
    teste_gravar_multiplos_arquivos();
    teste_deletar_arquivo();
    teste_deletar_arquivo_inexistente();
    
    printf("\nExecutando testes avancados...\n");
    teste_espaco_insuficiente();
    teste_fragmentacao();
    teste_arquivo_exato_um_setor();
    teste_arquivo_multiplos_setores();
    teste_sequencial_gravar_deletar();
    
    printf("\n=== RESUMO DOS TESTES ===\n");
    printf("Total de testes executados: %d\n", testes_executados);
    printf("Testes que passaram: %d\n", testes_passou);
    printf("Testes que falharam: %d\n", testes_falhou);
    
    if (testes_falhou == 0) {
        printf("\n  TODOS OS TESTES PASSARAM!  \n");
        return 0;
    } else {
        printf("\n   ALGUNS TESTES FALHARAM  \n");
        printf("Taxa de sucesso: %.1f%%\n", (double)testes_passou / testes_executados * 100);
        return 1;
    }
}