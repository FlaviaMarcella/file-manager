#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "gerenciador.h"

// Implementações das funções principais (sem main)

void inicia(ptnoSet *Area, ptnoArq *Arq, memoria Memo) {
    // Inicializar lista de setores livre como todo o disco
    *Arq = NULL;
    *Area = (ptnoSet)malloc(sizeof(noSet));
    (*Area)->inicio = 0;
    (*Area)->fim = TAMMEMORIA - 1;
    (*Area)->prox = NULL;
    
    // Limpa memória
    for (int i = 0; i < TAMMEMORIA; i++)
        for (int j = 0; j < TAMGRANULO; j++)
            Memo[i][j] = ' ';
}

int gravarArquivo(ptnoSet *Area, ptnoArq *Arq, memoria Memo, char nome[], char texto[]) {
    // Verificar se já existe um arquivo com o mesmo nome
    ptnoArq atual = *Arq;
    while (atual) {
        if (strcmp(atual->nome, nome) == 0) {
            return -1; // Retorna -1 para indicar que o arquivo já existe
        }
        atual = atual->prox;
    }
    
    int tam = strlen(texto);
    int setoresNecessarios = (tam + TAMGRANULO - 1) / TAMGRANULO;
    
    // Verificar se há espaço suficiente total
    int setoresDisponiveis = 0;
    ptnoSet temp = *Area;
    while (temp) {
        setoresDisponiveis += (temp->fim - temp->inicio + 1);
        temp = temp->prox;
    }
    
    if (setoresNecessarios > setoresDisponiveis) {
        return 0; // Espaço insuficiente
    }
    
    // Alocar setores e copiar dados
    ptnoSet setoresArquivo = NULL, *ultimoSetor = &setoresArquivo;
    int posTexto = 0, setoresUsados = 0;
    
    while (*Area && setoresUsados < setoresNecessarios) {
        ptnoSet atual = *Area;
        int setorTam = atual->fim - atual->inicio + 1;
        int setoresAlocar = (setoresNecessarios - setoresUsados < setorTam) ? 
                           (setoresNecessarios - setoresUsados) : setorTam;

        // Criar nó para setores do arquivo
        ptnoSet novo = malloc(sizeof(noSet));
        novo->inicio = atual->inicio;
        novo->fim = atual->inicio + setoresAlocar - 1;
        novo->prox = NULL;
        *ultimoSetor = novo;
        ultimoSetor = &(novo->prox);

        // Copiar dados para memória
        for (int i = novo->inicio; i <= novo->fim && posTexto < tam; i++) {
            for (int j = 0; j < TAMGRANULO && posTexto < tam; j++) {
                Memo[i][j] = texto[posTexto++];
            }
        }

        setoresUsados += setoresAlocar;

        // Atualizar lista de setores livres
        if (setoresAlocar == setorTam) {
            // Usou todo o bloco - remove da lista
            *Area = atual->prox;
            free(atual);
        } else {
            // Usou parte do bloco - atualiza início
            atual->inicio += setoresAlocar;
        }
    }

    // Criar arquivo na lista
    ptnoArq novoArq = malloc(sizeof(noArq));
    strcpy(novoArq->nome, nome);
    novoArq->caracteres = tam;
    novoArq->setores = setoresArquivo;
    novoArq->prox = *Arq;
    *Arq = novoArq;
    
    return 1; // Sucesso
}

int deletarArquivo(ptnoSet *Area, ptnoArq *Arq, memoria Memo, char nome[]) {
    ptnoArq atual = *Arq, anterior = NULL;
    while (atual && strcmp(atual->nome, nome) != 0) {
        anterior = atual;
        atual = atual->prox;
    }
    if (!atual) return 0; // Não encontrado

    // Liberar setores e limpar memória
    ptnoSet s = atual->setores;
    while (s) {
        for (int i = s->inicio; i <= s->fim; i++)
            for (int j = 0; j < TAMGRANULO; j++)
                Memo[i][j] = ' ';
        
        // Inserir setores de volta na lista de setores livres de forma ordenada
        ptnoSet novo = malloc(sizeof(noSet));
        novo->inicio = s->inicio;
        novo->fim = s->fim;
        
        // Inserir de forma ordenada na lista de setores livres
        ptnoSet anteriorLivre = NULL, atualLivre = *Area;
        while (atualLivre && atualLivre->inicio < novo->inicio) {
            anteriorLivre = atualLivre;
            atualLivre = atualLivre->prox;
        }
        
        if (anteriorLivre) {
            anteriorLivre->prox = novo;
        } else {
            *Area = novo;
        }
        novo->prox = atualLivre;
        
        // Tentar coalescência com setores adjacentes
        // Coalescência com setor anterior
        if (anteriorLivre && anteriorLivre->fim + 1 == novo->inicio) {
            anteriorLivre->fim = novo->fim;
            anteriorLivre->prox = novo->prox;
            free(novo);
            novo = anteriorLivre;
        }
        
        // Coalescência com setor posterior
        if (novo->prox && novo->fim + 1 == novo->prox->inicio) {
            ptnoSet tmp = novo->prox;
            novo->fim = tmp->fim;
            novo->prox = tmp->prox;
            free(tmp);
        }
        
        ptnoSet tmp = s;
        s = s->prox;
        free(tmp);
    }

    // Remover nó de arquivo da lista
    if (anterior)
        anterior->prox = atual->prox;
    else
        *Arq = atual->prox;
    free(atual);
    return 1;
}

void apresentarArquivo(ptnoArq Arq, memoria Memo, char nome[]) {
    ptnoArq atual = Arq;
    while (atual && strcmp(atual->nome, nome) != 0) {
        atual = atual->prox;
    }
    if (!atual) {
        printf("ERRO: Arquivo '%s' nao encontrado.\n", nome);
        return;
    }
    
    int charsRestantes = atual->caracteres;
    ptnoSet setor = atual->setores;

    printf("\"");
    while (setor && charsRestantes > 0) {
        for (int i = setor->inicio; i <= setor->fim && charsRestantes > 0; i++) {
            for (int j = 0; j < TAMGRANULO && charsRestantes > 0; j++) {
                putchar(Memo[i][j]);
                charsRestantes--;
            }
        }
        setor = setor->prox;
    }
    printf("\"");
}

void desfragmentarDisco(ptnoSet *Area, ptnoArq *Arq, memoria Memo) {
    if (!*Arq) {
        printf("    Nenhum arquivo para desfragmentar. Disco ja otimizado!\n");
        return;
    }
    
    // Contar arquivos antes
    int numArquivos = 0;
    ptnoArq temp = *Arq;
    while (temp) {
        numArquivos++;
        temp = temp->prox;
    }
    
    printf("    Encontrados %d arquivo(s) para reorganizar...\n", numArquivos);
    
    // Criar array temporário para armazenar dados dos arquivos
    typedef struct {
        char nome[13];
        int caracteres;
        char dados[TAMMEMORIA * TAMGRANULO];
    } ArquivoTemp;
    
    ArquivoTemp arquivos[100]; // Assumindo máximo de 100 arquivos
    int arquivosProcessados = 0;
    
    // 1. Extrair dados de todos os arquivos
    ptnoArq atual = *Arq;
    while (atual && arquivosProcessados < 100) {
        strcpy(arquivos[arquivosProcessados].nome, atual->nome);
        arquivos[arquivosProcessados].caracteres = atual->caracteres;
        
        // Extrair conteúdo do arquivo
        int posTexto = 0;
        ptnoSet setor = atual->setores;
        while (setor && posTexto < atual->caracteres) {
            for (int i = setor->inicio; i <= setor->fim && posTexto < atual->caracteres; i++) {
                for (int j = 0; j < TAMGRANULO && posTexto < atual->caracteres; j++) {
                    arquivos[arquivosProcessados].dados[posTexto++] = Memo[i][j];
                }
            }
            setor = setor->prox;
        }
        arquivos[arquivosProcessados].dados[posTexto] = '\0';
        
        arquivosProcessados++;
        atual = atual->prox;
    }
    
    printf("DISCO: Fazendo backup dos dados...\n");
    
    // 2. Limpar toda a estrutura atual
    // Liberar setores dos arquivos
    atual = *Arq;
    while (atual) {
        ptnoSet s = atual->setores;
        while (s) {
            ptnoSet tmp = s;
            s = s->prox;
            free(tmp);
        }
        ptnoArq tmpArq = atual;
        atual = atual->prox;
        free(tmpArq);
    }
    
    // Liberar lista de setores livres
    ptnoSet areaAtual = *Area;
    while (areaAtual) {
        ptnoSet tmp = areaAtual;
        areaAtual = areaAtual->prox;
        free(tmp);
    }
    
    printf("REORG: Reorganizando estruturas...\n");
    
    // 3. Reinicializar sistema
    inicia(Area, Arq, Memo);
    
    // 4. Regravar arquivos sequencialmente (isso os colocará em posições contíguas)
    printf("    Regravando arquivos em posicoes contiguas...\n");
    for (int i = 0; i < arquivosProcessados; i++) {
        if (!gravarArquivo(Area, Arq, Memo, arquivos[i].nome, arquivos[i].dados)) {
            printf("ERRO: Erro ao regravar arquivo '%s' durante desfragmentacao.\n", arquivos[i].nome);
        }
    }
    
    printf("OK: Desfragmentacao concluida! %d arquivo(s) reorganizado(s) com sucesso.\n", arquivosProcessados);
    printf("    Memoria otimizada - todos os arquivos agora estao em setores contiguos.\n");
}

void ajuda(void) {
    printf("\n");
    printf("========================================\n");
    printf("       GERENCIADOR DE ARQUIVOS\n");
    printf("========================================\n");
    printf("Comandos disponiveis:\n");
    printf("  G nome.txt texto  - Gravar arquivo\n");
    printf("  D nome.txt        - Deletar arquivo\n");
    printf("  A nome.txt        - Mostrar conteudo\n");
    printf("  R                 - Desfragmentar disco\n");
    printf("  M                 - Mostrar estruturas\n");
    printf("  H                 - Mostrar esta ajuda\n");
    printf("  F                 - Finalizar programa\n");
    printf("========================================\n");
}

void mostraSetores(ptnoSet Area, const char *msg) {
    printf("\n%s\n", msg);
    ptnoSet atual = Area;
    if (!atual) {
        printf("  -> Nenhum setor livre disponivel\n");
        return;
    }
    
    while (atual) {
        printf("  -> Setores %d a %d (%d setores)\n", 
               atual->inicio, atual->fim, atual->fim - atual->inicio + 1);
        atual = atual->prox;
    }
}

void mostraArquivos(ptnoArq Arq) {
    printf("\n   ARQUIVOS ARMAZENADOS:\n");
    if (!Arq) {
        printf("  -> Nenhum arquivo encontrado\n");
        return;
    }
    
    ptnoArq atual = Arq;
    int contador = 1;
    while (atual) {
        printf("  %d. %-12s (%d chars) - Setores: ", 
               contador++, atual->nome, atual->caracteres);
        
        ptnoSet s = atual->setores;
        while (s) {
            if (s->inicio == s->fim) {
                printf("[%d]", s->inicio);
            } else {
                printf("[%d-%d]", s->inicio, s->fim);
            }
            s = s->prox;
            if (s) printf(" ");
        }
        printf("\n");
        atual = atual->prox;
    }
}

void mostraMemoria(memoria Memo) {
    printf("\n[DISCO] MAPA DE MEMORIA:\n");
    printf("+--------+-------------+\n");
    printf("| Setor  |  Conteudo   |\n");
    printf("+--------+-------------+\n");
    
    for (int i = 0; i < TAMMEMORIA; i++) {
        printf("|   %2d   | ", i);
        
        // Verificar se o setor está vazio
        int vazio = 1;
        for (int j = 0; j < TAMGRANULO; j++) {
            if (Memo[i][j] != ' ') {
                vazio = 0;
                break;
            }
        }
        
        if (vazio) {
            printf("   [vazio]   |\n");
        } else {
            for (int j = 0; j < TAMGRANULO; j++) {
                putchar(Memo[i][j]);
            }
            printf("         |\n");
        }
    }
    printf("+--------+-------------+\n");
}