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

// Implementações copiadas do main.c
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

void desfragmentarDisco(ptnoSet *Area, ptnoArq *Arq, memoria Memo) {
    if (!*Arq) {
        printf("Nenhum arquivo para desfragmentar.");
        return;
    }
    
    // Criar array temporário para armazenar dados dos arquivos
    typedef struct {
        char nome[13];
        int caracteres;
        char dados[TAMMEMORIA * TAMGRANULO];
    } ArquivoTemp;
    
    ArquivoTemp arquivos[100]; // Assumindo máximo de 100 arquivos
    int numArquivos = 0;
    
    // 1. Extrair dados de todos os arquivos
    ptnoArq atual = *Arq;
    while (atual && numArquivos < 100) {
        strcpy(arquivos[numArquivos].nome, atual->nome);
        arquivos[numArquivos].caracteres = atual->caracteres;
        
        // Extrair conteúdo do arquivo
        int posTexto = 0;
        ptnoSet setor = atual->setores;
        while (setor && posTexto < atual->caracteres) {
            for (int i = setor->inicio; i <= setor->fim && posTexto < atual->caracteres; i++) {
                for (int j = 0; j < TAMGRANULO && posTexto < atual->caracteres; j++) {
                    arquivos[numArquivos].dados[posTexto++] = Memo[i][j];
                }
            }
            setor = setor->prox;
        }
        arquivos[numArquivos].dados[posTexto] = '\0';
        
        numArquivos++;
        atual = atual->prox;
    }
    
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
    
    // 3. Reinicializar sistema
    inicia(Area, Arq, Memo);
    
    // 4. Regravar arquivos sequencialmente (isso os colocará em posições contíguas)
    for (int i = 0; i < numArquivos; i++) {
        if (!gravarArquivo(Area, Arq, Memo, arquivos[i].nome, arquivos[i].dados)) {
            printf("Erro ao regravar arquivo %s durante desfragmentacao.", arquivos[i].nome);
        }
    }
    
    printf("Desfragmentacao concluida! %d arquivo(s) reorganizado(s).", numArquivos);
}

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
    size_t pos = 0;
    size_t conteudo_len = strlen(conteudo_esperado);

    while (setor && charsRestantes > 0 && pos < conteudo_len) {
        for (int i = setor->inicio; i <= setor->fim && charsRestantes > 0 && pos < conteudo_len; i++) {
            for (int j = 0; j < TAMGRANULO && charsRestantes > 0 && pos < conteudo_len; j++) {
                if (Memo[i][j] != conteudo_esperado[pos]) {
                    return 0;
                }
                charsRestantes--;
                pos++;
            }
        }
        setor = setor->prox;
    }
    
    return (pos == conteudo_len);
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
        imprimir_resultado_teste("Verificação nome duplicado", 1, "");
    } else {
        char erro[200];
        sprintf(erro, "resultado1=%d, resultado2=%d, arquivos=%d, conteudo=%d", 
                resultado1, resultado2, num_arquivos, conteudo_correto);
        imprimir_resultado_teste("Verificação nome duplicado", 0, erro);
    }
}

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

// =============== TESTES DE DESFRAGMENTAÇÃO ===============

void teste_desfragmentacao_basica() {
    setup_teste();
    
    // Gravar alguns arquivos
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq1.txt", "primeiro");
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq2.txt", "segundo");
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq3.txt", "terceiro");
    
    // Deletar o do meio para criar fragmentação
    deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, "arq2.txt");
    
    // Executar desfragmentação
    desfragmentarDisco(&Area_teste, &Arq_teste, Memo_teste);
    
    // Verificar se ainda temos os arquivos corretos
    int passou = (contar_arquivos(Arq_teste) == 2 &&
                  arquivo_existe(Arq_teste, "arq1.txt") &&
                  arquivo_existe(Arq_teste, "arq3.txt") &&
                  !arquivo_existe(Arq_teste, "arq2.txt") &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "arq1.txt", "primeiro") &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "arq3.txt", "terceiro"));
    
    if (passou) {
        imprimir_resultado_teste("Desfragmentação básica", 1, "");
    } else {
        imprimir_resultado_teste("Desfragmentação básica", 0, "Arquivos não preservados após desfragmentação");
    }
}

void teste_desfragmentacao_arquivo_vazio() {
    setup_teste();
    
    // Tentar desfragmentar sem arquivos
    desfragmentarDisco(&Area_teste, &Arq_teste, Memo_teste);
    
    // Verificar se não há arquivos e toda memória está livre
    int passou = (contar_arquivos(Arq_teste) == 0 &&
                  contar_setores_livres(Area_teste) == TAMMEMORIA);
    
    if (passou) {
        imprimir_resultado_teste("Desfragmentação arquivo vazio", 1, "");
    } else {
        imprimir_resultado_teste("Desfragmentação arquivo vazio", 0, "Estado incorreto após desfragmentação vazia");
    }
}

void teste_desfragmentacao_sequencial() {
    setup_teste();
    
    // Gravar arquivos
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "a.txt", "aaa");
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "b.txt", "bbbbbb");
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "c.txt", "cc");
    
    // Deletar alguns para fragmentar
    deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, "a.txt");
    deletarArquivo(&Area_teste, &Arq_teste, Memo_teste, "c.txt");
    
    // Gravar novo arquivo
    gravarArquivo(&Area_teste, &Arq_teste, Memo_teste, "d.txt", "dddd");
    
    // Desfragmentar
    desfragmentarDisco(&Area_teste, &Arq_teste, Memo_teste);
    
    // Verificar integridade dos dados
    int passou = (contar_arquivos(Arq_teste) == 2 &&
                  arquivo_existe(Arq_teste, "b.txt") &&
                  arquivo_existe(Arq_teste, "d.txt") &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "b.txt", "bbbbbb") &&
                  verificar_conteudo_arquivo(Arq_teste, Memo_teste, "d.txt", "dddd"));
    
    if (passou) {
        imprimir_resultado_teste("Desfragmentação sequencial", 1, "");
    } else {
        imprimir_resultado_teste("Desfragmentação sequencial", 0, "Dados corrompidos na desfragmentação sequencial");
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