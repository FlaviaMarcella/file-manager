#ifndef GERENCIADOR_H
#define GERENCIADOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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

// Declarações das funções principais
void inicia(ptnoSet *Area, ptnoArq *Arq, memoria Memo);
int gravarArquivo(ptnoSet *Area, ptnoArq *Arq, memoria Memo, char nome[], char texto[]);
int deletarArquivo(ptnoSet *Area, ptnoArq *Arq, memoria Memo, char nome[]);
void apresentarArquivo(ptnoArq Arq, memoria Memo, char nome[]);
void desfragmentarDisco(ptnoSet *Area, ptnoArq *Arq, memoria Memo);
void mostraSetores(ptnoSet Area, const char *msg);
void mostraArquivos(ptnoArq Arq);
void mostraMemoria(memoria Memo);
void ajuda();

#endif