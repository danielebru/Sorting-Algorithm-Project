#ifndef ARQUIVO_H_INCLUDED
#define ARQUIVO_H_INCLUDED

void montar_nome_arquivo(char *destino, int k);
int  carregar_vetor(const char *nome_arquivo, int *vetor, int n);

void iniciar_arquivo_resultado(const char *nome_arquivo);
void escreve_arquivo(const char *nome_arquivo, const char *arquivo_dados, int n, double inicio, double fim, double tempo);

void salvar_vetor(const char *nome_arquivo, const int *vetor, int n);

#endif
