#include <stdio.h>
#include <stdlib.h>
#include "treesort_avl.h"


int altura(NoAVL *no)
{
    if (no == NULL) return 0;
    return no->altura;
}

int maior(int a, int b)
{
    return (a > b) ? a : b;
}

void atualizar_altura(NoAVL *no)
{
    no->altura = 1 + maior(altura(no->esq), altura(no->dir));
}

// Fator de balanceamento: tem que ficar entre -1 e +1
int fator_balanceamento(NoAVL *no)
{
    if (no == NULL) return 0;
    return altura(no->esq) - altura(no->dir);
}

NoAVL *novo_no(int valor)
{
    NoAVL *no = (NoAVL *) malloc(sizeof(NoAVL));
    if (no == NULL) {
        printf("ERRO: sem memoria\n");
        exit(1);
    }
    no->valor = valor;
    no->quantidade = 1;
    no->altura = 1;
    no->esq = NULL;
    no->dir = NULL;
    return no;
}

NoAVL *rotacao_direita(NoAVL *y)
{
    NoAVL *x  = y->esq;
    NoAVL *T2 = x->dir;

    x->dir = y;
    y->esq = T2;

    atualizar_altura(y);
    atualizar_altura(x);
    return x;
}


NoAVL *rotacao_esquerda(NoAVL *x)
{
    NoAVL *y  = x->dir;
    NoAVL *T2 = y->esq;

    y->esq = x;
    x->dir = T2;

    atualizar_altura(x);
    atualizar_altura(y);
    return y;
}


NoAVL *avl_inserir(NoAVL *raiz, int valor)
{
    int fb;

    if (raiz == NULL)
        return novo_no(valor);

    if (valor < raiz->valor)
        raiz->esq = avl_inserir(raiz->esq, valor);
    else if (valor > raiz->valor)
        raiz->dir = avl_inserir(raiz->dir, valor);
    else {
        raiz->quantidade++;
        return raiz;
    }

    atualizar_altura(raiz);

    fb = fator_balanceamento(raiz);

    if (fb > 1 && valor < raiz->esq->valor)
        return rotacao_direita(raiz);

    if (fb < -1 && valor > raiz->dir->valor)
        return rotacao_esquerda(raiz);

    if (fb > 1 && valor > raiz->esq->valor) {
        raiz->esq = rotacao_esquerda(raiz->esq);
        return rotacao_direita(raiz);
    }

    if (fb < -1 && valor < raiz->dir->valor) {
        raiz->dir = rotacao_direita(raiz->dir);
        return rotacao_esquerda(raiz);
    }

    return raiz;
}

void avl_liberar(NoAVL *raiz)
{
    if (raiz != NULL) {
        avl_liberar(raiz->esq);
        avl_liberar(raiz->dir);
        free(raiz);
    }
}


void em_ordem(NoAVL *raiz, int *vetor, int *pos)
{
    int i;
    if (raiz == NULL) return;

    em_ordem(raiz->esq, vetor, pos);
    for (i = 0; i < raiz->quantidade; i++) {
        vetor[*pos] = raiz->valor;
        (*pos)++;
    }
    em_ordem(raiz->dir, vetor, pos);
}

void tree_sort_avl(int *vetor, int n)
{
    NoAVL *raiz = NULL;
    int i, pos = 0;

    for (i = 0; i < n; i++)
        raiz = avl_inserir(raiz, vetor[i]);

    em_ordem(raiz, vetor, &pos);
    avl_liberar(raiz);
}
