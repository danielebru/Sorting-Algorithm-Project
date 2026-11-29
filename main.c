#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "arquivo.h"
#include "selection.h"
#include "treesort_avl.h"

#define TAMANHO 50000
#define QTD_ARQUIVOS 10


void executar_testes(const char *nome_metodo,
                     const char *prefixo,
                     void (*ordenar)(int *, int),
                     const char *arquivo_resultado)
{
    char nome_arquivo[100];
        char nome_saida[100];
    int *vetor;
    int k, n;
    clock_t inicio, fim;
    double tempo, t_inicio, t_fim;

    iniciar_arquivo_resultado(arquivo_resultado);

    printf("\n===== %s =====\n", nome_metodo);
        printf("%-20s %8s %12s %12s %12s\n",
           "Arquivo", "n", "Inicio (s)", "Fim (s)", "Tempo (s)");
    printf("---------------------------------------------------------------------\n");

    for (k = 1; k <= QTD_ARQUIVOS; k++) {

        n = k * TAMANHO;
        montar_nome_arquivo(nome_arquivo, k);

        vetor = (int *) calloc(n, sizeof(int));
        if (vetor == NULL) {
            printf("ERRO: sem memoria\n");
            return;
        }

        if (carregar_vetor(nome_arquivo, vetor, n) != n) {
            printf("Problema ao ler %s\n", nome_arquivo);
            free(vetor);
            return;
        }

        inicio = clock();
        ordenar(vetor, n);
        fim = clock();

        t_inicio = (double) inicio / CLOCKS_PER_SEC;
        t_fim    = (double) fim    / CLOCKS_PER_SEC;
        tempo    = t_fim - t_inicio;

        printf("%-20s %8d %12.4f %12.4f %12.4f\n",
               nome_arquivo, n, t_inicio, t_fim, tempo);

        escreve_arquivo(arquivo_resultado, nome_arquivo, n,
                        t_inicio, t_fim, tempo);
        sprintf(nome_saida, "dados/ordenados/%s_dados%d.txt", prefixo, k);
        salvar_vetor(nome_saida, vetor, n);

        free(vetor);
    }

    printf("Resultados salvos em %s\n", arquivo_resultado);
}

int main()
{
   executar_testes("Tree Sort AVL", "treesort", tree_sort_avl,
                    "dados/resultados/resultados_tree_sort_avl.txt");

    executar_testes("Selection Sort", "selection", selection_sort,
                    "dados/resultados/resultados_selection.txt");

    return 0;
}
