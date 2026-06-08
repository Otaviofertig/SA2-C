#include <stdlib.h>
#include "arvore.h"

No *criarNo(int valor) {
    No *n = malloc(sizeof(No));
    n->valor = valor;
    n->esq = n->dir = NULL;
    return n;
}

No *inserirNaArvore(No *raiz, int valor) {
    if (raiz == NULL) return criarNo(valor);
    if (valor < raiz->valor)
        raiz->esq = inserirNaArvore(raiz->esq, valor);
    else if (valor > raiz->valor)
        raiz->dir = inserirNaArvore(raiz->dir, valor);
    return raiz;
}

int buscarNaArvore(No *raiz, int valor, int *comparacoes) {
    *comparacoes = 0;
    while (raiz != NULL) {
        (*comparacoes)++;
        if (valor == raiz->valor) return 1;
        if (valor < raiz->valor) raiz = raiz->esq;
        else raiz = raiz->dir;
    }
    return 0;
}

int alturaArvore(No *raiz) {
    if (raiz == NULL) return 0;
    int esq = alturaArvore(raiz->esq);
    int dir = alturaArvore(raiz->dir);
    if (esq > dir) return 1 + esq;
    return 1 + dir;
}

void liberarArvore(No *raiz) {
    if (raiz == NULL) return;
    liberarArvore(raiz->esq);
    liberarArvore(raiz->dir);
    free(raiz);
}
