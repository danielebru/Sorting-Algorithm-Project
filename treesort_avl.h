#ifndef TREESORT_AVL_H_INCLUDED
#define TREESORT_AVL_H_INCLUDED

typedef struct NoAVL {
    int valor;
    int quantidade;
    int altura;
    struct NoAVL *esq;
    struct NoAVL *dir;
} NoAVL;

NoAVL *avl_inserir(NoAVL *raiz, int valor);
void avl_liberar(NoAVL *raiz);
void tree_sort_avl(int *vetor, int n);

#endif
