#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "gerenciador.h"

int main(void) {
    ptnoSet Area;
    ptnoArq Arq;
    memoria Memo;
    char com[3], nome[13], texto[TAMMEMORIA * TAMGRANULO];

    inicia(&Area, &Arq, Memo);

    // Mensagem de boas-vindas
    printf("\n");
    printf("==========================================\n");
    printf("        GERENCIADOR DE ARQUIVOS         \n");
    printf("           Sistema Iniciado!            \n");
    printf("==========================================\n");
    printf("Digite 'H' para ver os comandos disponiveis.\n\n");

    do {
        printf("ARQUIVO > ");
        scanf("%2s", com);
        com[0] = toupper(com[0]);

        switch (com[0]) {
            case 'G':
                scanf("%12s %[^\n]", nome, texto);
                int resultado = gravarArquivo(&Area, &Arq, Memo, nome, texto);
                if (resultado == 1)
                    printf("OK: Arquivo '%s' gravado com sucesso!\n", nome);
                else if (resultado == -1)
                    printf("ERRO: Ja existe um arquivo com o nome '%s'.\n", nome);
                else
                    printf("ERRO: Espaco insuficiente para gravar o arquivo.\n");
                break;

            case 'D':
                scanf("%12s", nome);
                if (deletarArquivo(&Area, &Arq, Memo, nome))
                    printf("DELETE: Arquivo '%s' deletado com sucesso!\n", nome);
                else
                    printf("ERRO: Arquivo '%s' nao encontrado.\n", nome);
                break;

            case 'A':
                scanf("%12s", nome);
                printf("\nARQUIVO CONTEUDO DO ARQUIVO '%s':\n", nome);
                printf("-----------------------------\n");
                apresentarArquivo(Arq, Memo, nome);
                printf("\n-----------------------------\n");
                break;

            case 'R':
                printf("\nDEFRAG: Iniciando desfragmentacao...\n");
                desfragmentarDisco(&Area, &Arq, Memo);
                break;

            case 'M':
                printf("\n");
                printf("==========================================\n");
                printf("            STATUS DO SISTEMA             \n");
                printf("==========================================\n");
                mostraSetores(Area, "  SETORES LIVRES:");
                mostraArquivos(Arq);
                mostraMemoria(Memo);
                break;

            case 'H':
                ajuda();
                break;

            default:
                if (com[0] != 'F')
                    printf(" Comando invalido! Digite 'H' para ver a ajuda.\n");
        }
    } while (com[0] != 'F');

    printf("\n");
    printf("==========================================\n");
    printf("          PROGRAMA FINALIZADO!            \n");
    printf("       Obrigado por usar o sistema!       \n");
    printf("==========================================\n");
    printf("\n");
    
    return EXIT_SUCCESS;
}