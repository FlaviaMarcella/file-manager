#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "gerenciador.h"

// Variáveis globais para testes
ptnoSet Area_teste;
ptnoArq Arq_teste;
memoria Memo_teste;

// Estatísticas de testes
int testes_executados = 0;
int testes_passou = 0;
int testes_falhou = 0;

// Funções auxiliares
void setup_teste() {
    inicia(&Area_teste, &Arq_teste, Memo_teste);
}

void imprimir_resultado_teste(const char* nome, int passou, const char* erro) {
    testes_executados++;
    if (passou) {
        printf("PASSOU: %s\n", nome);
        testes_passou++;
    } else {
        printf("FALHOU: %s - %s\n", nome, erro);
        testes_falhou++;
    }
}

int contar_arquivos(ptnoArq Arq) {
    int count = 0;
    ptnoArq atual = Arq;
    while (atual) {
        count++;
        atual = atual->prox;
    }
    return count;
}

int contar_setores_livres(ptnoSet Area) {
    int count = 0;
    ptnoSet atual = Area;
    while (atual) {
        count += (atual->fim - atual->inicio + 1);
        atual = atual->prox;
    }
    return count;
}

int verificar_conteudo_arquivo(ptnoArq Arq, memoria Memo, char nome[], char conteudo_esperado[]) {
    ptnoArq atual = Arq;
    while (atual && strcmp(atual->nome, nome) != 0) {
        atual = atual->prox;
    }
    if (!atual) return 0;
    
    int charsRestantes = atual->caracteres;
    ptnoSet setor = atual->setores;
    size_t pos = 0;
    size_t conteudo_len = strlen(conteudo_esperado);

    while (setor && charsRestantes > 0 && pos < conteudo_len) {
        for (int i = setor->inicio; i <= setor->fim && charsRestantes > 0 && pos < conteudo_len; i++) {
            for (int j = 0; j < TAMGRANULO && charsRestantes > 0 && pos < conteudo_len; j++) {
                if (Memo[i][j] != conteudo_esperado[pos]) {
                    return 0;
                }
                pos++;
                charsRestantes--;
            }
        }
        setor = setor->prox;
    }
    
    return (pos == conteudo_len);
}

// =============== TESTES ===============

void teste_inicializacao() {
    setup_teste();
    
    int setores_livres = contar_setores_livres(Area_teste);
    int num_arquivos = contar_arquivos(Arq_teste);
    
    int passou = (setores_livres == TAMMEMORIA && num_arquivos == 0);
    
    if (passou) {
        imprimir_resultado_teste("Inicializacao - Memoria completamente livre", 1, "");
    } else {
        char erro[100];
        sprintf(erro, "Setores livres: %d, Arquivos: %d", setores_livres, num_arquivos);
        imprimir_resultado_teste("Inicializacao - Memoria completamente livre", 0, erro);
    }
}

void teste_gravar_arquivo_simples() {
    setup_teste();
    
    int resultado = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "test.txt", "hello");
    int num_arquivos = contar_arquivos(Arq_teste);
    int conteudo_correto = verificar_conteudo_arquivo(Arq_teste, Memo_teste, "test.txt", "hello");
    
    int passou = (resultado == 1 && num_arquivos == 1 && conteudo_correto);
    
    if (passou) {
        imprimir_resultado_teste("Gravar arquivo simples", 1, "");
    } else {
        char erro[150];
        sprintf(erro, "resultado=%d, arquivos=%d, conteudo=%d", resultado, num_arquivos, conteudo_correto);
        imprimir_resultado_teste("Gravar arquivo simples", 0, erro);
    }
}

void teste_gravar_multiplos_arquivos() {
    setup_teste();
    
    int r1 = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq1.txt", "arquivo1");
    int r2 = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq2.txt", "arquivo2");
    int num_arquivos = contar_arquivos(Arq_teste);
    
    int passou = (r1 == 1 && r2 == 1 && num_arquivos == 2);
    
    if (passou) {
        imprimir_resultado_teste("Gravar multiplos arquivos", 1, "");
    } else {
        char erro[100];
        sprintf(erro, "r1=%d, r2=%d, arquivos=%d", r1, r2, num_arquivos);
        imprimir_resultado_teste("Gravar multiplos arquivos", 0, erro);
    }
}

void teste_deletar_arquivo() {
    setup_teste();
    
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "test.txt", "conteudo");
    int resultado = deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, "test.txt");
    int num_arquivos = contar_arquivos(Arq_teste);
    
    int passou = (resultado == 1 && num_arquivos == 0);
    
    if (passou) {
        imprimir_resultado_teste("Deletar arquivo", 1, "");
    } else {
        char erro[100];
        sprintf(erro, "resultado=%d, arquivos=%d", resultado, num_arquivos);
        imprimir_resultado_teste("Deletar arquivo", 0, erro);
    }
}

void teste_deletar_arquivo_inexistente() {
    setup_teste();
    
    int resultado = deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, "inexistente.txt");
    int num_arquivos = contar_arquivos(Arq_teste);
    
    int passou = (resultado == 0 && num_arquivos == 0);
    
    if (passou) {
        imprimir_resultado_teste("Deletar arquivo inexistente", 1, "");
    } else {
        char erro[100];
        sprintf(erro, "resultado=%d, arquivos=%d", resultado, num_arquivos);
        imprimir_resultado_teste("Deletar arquivo inexistente", 0, erro);
    }
}

void teste_arquivo_nome_duplicado() {
    setup_teste();
    
    // Gravar primeiro arquivo
    int resultado1 = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arquivo.txt", "conteudo1");
    
    // Tentar gravar segundo arquivo com mesmo nome
    int resultado2 = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arquivo.txt", "conteudo2");
    
    // Verificar se apenas 1 arquivo existe
    int num_arquivos = contar_arquivos(Arq_teste);
    
    // Verificar se o conteúdo é do primeiro arquivo
    int conteudo_correto = verificar_conteudo_arquivo(Arq_teste, Memo_teste, "arquivo.txt", "conteudo1");
    
    int passou = (resultado1 == 1 && resultado2 == -1 && num_arquivos == 1 && conteudo_correto);
    
    if (passou) {
        imprimir_resultado_teste("Verificacao nome duplicado", 1, "");
    } else {
        char erro[200];
        sprintf(erro, "resultado1=%d, resultado2=%d, arquivos=%d, conteudo=%d", 
                resultado1, resultado2, num_arquivos, conteudo_correto);
        imprimir_resultado_teste("Verificacao nome duplicado", 0, erro);
    }
}

void teste_espaco_insuficiente() {
    setup_teste();
    
    // Criar texto maior que a capacidade total (TAMMEMORIA * TAMGRANULO = 90)
    char texto_grande[TAMMEMORIA * TAMGRANULO + 10];
    for (int i = 0; i < TAMMEMORIA * TAMGRANULO + 5; i++) {
        texto_grande[i] = 'A' + (i % 26);
    }
    texto_grande[TAMMEMORIA * TAMGRANULO + 5] = '\0';
    
    int resultado = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "grande.txt", texto_grande);
    
    int passou = (resultado == 0 && contar_arquivos(Arq_teste) == 0);
    
    if (passou) {
        imprimir_resultado_teste("Espaco insuficiente", 1, "");
    } else {
        imprimir_resultado_teste("Espaco insuficiente", 0, "Deveria retornar 0 quando não há espaço suficiente");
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
    
    // Gravar novo arquivo que deve reutilizar o espaço
    int resultado = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "novo.txt", "novotexto");
    int conteudo_correto = verificar_conteudo_arquivo(Arq_teste, Memo_teste, "novo.txt", "novotexto");
    
    int passou = (resultado == 1 && conteudo_correto && contar_arquivos(Arq_teste) == 3);
    
    if (passou) {
        imprimir_resultado_teste("Fragmentacao e reuso", 1, "");
    } else {
        char erro[150];
        sprintf(erro, "resultado=%d, conteudo=%d, arquivos=%d", resultado, conteudo_correto, contar_arquivos(Arq_teste));
        imprimir_resultado_teste("Fragmentacao e reuso", 0, erro);
    }
}

void teste_arquivo_exato_um_setor() {
    setup_teste();
    
    // Arquivo com exatamente TAMGRANULO caracteres
    char texto[TAMGRANULO + 1];
    for (int i = 0; i < TAMGRANULO; i++) {
        texto[i] = 'A' + i;
    }
    texto[TAMGRANULO] = '\0';
    
    int resultado = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "exato.txt", texto);
    int conteudo_correto = verificar_conteudo_arquivo(Arq_teste, Memo_teste, "exato.txt", texto);
    
    int passou = (resultado == 1 && conteudo_correto);
    
    if (passou) {
        imprimir_resultado_teste("Arquivo exato um setor", 1, "");
    } else {
        char erro[100];
        sprintf(erro, "resultado=%d, conteudo=%d", resultado, conteudo_correto);
        imprimir_resultado_teste("Arquivo exato um setor", 0, erro);
    }
}

void teste_arquivo_multiplos_setores() {
    setup_teste();
    
    // Arquivo que ocupa vários setores
    char texto_longo[25];
    for (int i = 0; i < 24; i++) {
        texto_longo[i] = 'A' + (i % 26);
    }
    texto_longo[24] = '\0';
    
    int resultado = gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "longo.txt", texto_longo);
    int conteudo_correto = verificar_conteudo_arquivo(Arq_teste, Memo_teste, "longo.txt", texto_longo);
    
    int passou = (resultado == 1 && conteudo_correto);
    
    if (passou) {
        imprimir_resultado_teste("Arquivo multiplos setores", 1, "");
    } else {
        char erro[100];
        sprintf(erro, "resultado=%d, conteudo=%d", resultado, conteudo_correto);
        imprimir_resultado_teste("Arquivo multiplos setores", 0, erro);
    }
}

void teste_sequencial_gravar_deletar() {
    setup_teste();
    
    // Teste de estresse: gravar e deletar sequencialmente
    int sucesso = 1;
    
    for (int i = 0; i < 5; i++) {
        char nome[20], conteudo[20];
        sprintf(nome, "temp%d.txt", i);
        sprintf(conteudo, "conteudo%d", i);
        
        if (gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, nome, conteudo) != 1) {
            sucesso = 0;
            break;
        }
        
        if (deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, nome) != 1) {
            sucesso = 0;
            break;
        }
    }
    
    int memoria_limpa = (contar_arquivos(Arq_teste) == 0 && contar_setores_livres(Area_teste) == TAMMEMORIA);
    
    int passou = (sucesso && memoria_limpa);
    
    if (passou) {
        imprimir_resultado_teste("Sequencial gravar/deletar", 1, "");
    } else {
        char erro[100];
        sprintf(erro, "sucesso=%d, memoria_limpa=%d", sucesso, memoria_limpa);
        imprimir_resultado_teste("Sequencial gravar/deletar", 0, erro);
    }
}

void teste_desfragmentacao_basica() {
    setup_teste();
    
    // Criar fragmentação
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "a.txt", "aaa");
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "b.txt", "bbb");
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "c.txt", "ccc");
    deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, "b.txt");
    
    // Desfragmentar
    desfragmentarDisco(&Area_teste, &Arq_teste, Memo_teste);
    
    // Verificar se os arquivos ainda existem com conteúdo correto
    int passou = (contar_arquivos(Arq_teste) == 2 &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "a.txt", "aaa") &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "c.txt", "ccc"));
    
    if (passou) {
        imprimir_resultado_teste("Desfragmentacao basica", 1, "");
    } else {
        imprimir_resultado_teste("Desfragmentacao basica", 0, "Dados corrompidos na desfragmentação");
    }
}

void teste_desfragmentacao_arquivo_vazio() {
    setup_teste();
    
    // Tentar desfragmentar sem arquivos
    desfragmentarDisco(&Area_teste, &Arq_teste, Memo_teste);
    
    int passou = (contar_arquivos(Arq_teste) == 0 && contar_setores_livres(Area_teste) == TAMMEMORIA);
    
    if (passou) {
        imprimir_resultado_teste("Desfragmentacao arquivo vazio", 1, "");
    } else {
        imprimir_resultado_teste("Desfragmentacao arquivo vazio", 0, "Estado incorreto após desfragmentação vazia");
    }
}

void teste_desfragmentacao_sequencial() {
    setup_teste();
    
    // Criar vários arquivos pequenos
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "a.txt", "aaaa");
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "b.txt", "bbbb");
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "c.txt", "cccc");
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "d.txt", "dddd");
    
    // Deletar alguns no meio
    deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, "b.txt");
    deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, "c.txt");
    
    // Desfragmentar
    desfragmentarDisco(&Area_teste, &Arq_teste, Memo_teste);
    
    // Verificar integridade
    int passou = (contar_arquivos(Arq_teste) == 2 &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "a.txt", "aaaa") &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "d.txt", "dddd"));
    
    if (passou) {
        imprimir_resultado_teste("Desfragmentacao sequencial", 1, "");
    } else {
        imprimir_resultado_teste("Desfragmentacao sequencial", 0, "Dados corrompidos na desfragmentação sequencial");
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
    teste_arquivo_nome_duplicado();
    
    printf("\nExecutando testes avancados...\n");
    teste_espaco_insuficiente();
    teste_fragmentacao();
    teste_arquivo_exato_um_setor();
    teste_arquivo_multiplos_setores();
    teste_sequencial_gravar_deletar();
    
    printf("\nExecutando testes de desfragmentacao...\n");
    teste_desfragmentacao_basica();
    teste_desfragmentacao_arquivo_vazio();
    teste_desfragmentacao_sequencial();
    
    printf("\n=== RESUMO DOS TESTES ===\n");
    printf("Total de testes executados: %d\n", testes_executados);
    printf("Testes que passaram: %d\n", testes_passou);
    printf("Testes que falharam: %d\n", testes_falhou);
    
    if (testes_falhou == 0) {
        printf("\n TODOS OS TESTES PASSARAM! \n");
        return 0;
    } else {
        printf("\n ALGUNS TESTES FALHARAM \n");
        printf("Taxa de sucesso: %.1f%%\n", (double)testes_passou / testes_executados * 100);
        return 1;
    }
}