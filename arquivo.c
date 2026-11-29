#include <stdio.h>
#include "arquivo.h"

void montar_nome_arquivo(char *destino, int k)
{
    sprintf(destino, "dados/dados%d.txt", k);
}


int carregar_vetor(const char *nome_arquivo, int *vetor, int n)
{
    FILE *arq = fopen(nome_arquivo, "r");
    int i = 0;

    if (arq == NULL) {
        printf("ERRO: nao abriu '%s'\n", nome_arquivo);
        return -1;
    }

    while (i < n && fscanf(arq, "%d", &vetor[i]) == 1) {
        i++;
    }

    fclose(arq);
    return i;
}

void iniciar_arquivo_resultado(const char *nome_arquivo)
{
    FILE *arq = fopen(nome_arquivo, "w");
    if (arq == NULL) {
        printf("ERRO: nao criou '%s'\n", nome_arquivo);
        return;
    }
    fprintf(arq, "%-20s %8s %12s %12s %12s\n", "Arquivo", "n", "Inicio(s)", "Fim(s)", "Tempo(s)");
    fclose(arq);
}

void escreve_arquivo(const char *nome_arquivo, const char *arquivo_dados, int n, double inicio, double fim, double tempo)
{
    FILE *arq = fopen(nome_arquivo, "a");
    if (arq == NULL) {
        printf("ERRO: nao abriu '%s'\n", nome_arquivo);
        return;
    }
    fprintf(arq, "%-20s %8d %12.4f %12.4f %12.4f\n", arquivo_dados, n, inicio, fim, tempo);
    fclose(arq);
}


void salvar_vetor(const char *nome_arquivo, const int *vetor, int n)
{
    FILE *arq = fopen(nome_arquivo, "w");
    int i;

    if (arq == NULL) {
        printf("ERRO: nao criou '%s'\n", nome_arquivo);
        return;
    }

    for (i = 0; i < n; i++) {
        fprintf(arq, "%d\n", vetor[i]);
    }

    fclose(arq);
}
