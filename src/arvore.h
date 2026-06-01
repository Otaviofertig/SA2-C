#ifndef ARVORE_H
#define ARVORE_H

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No *criarNo(int valor);
No *inserirNaArvore(No *raiz, int valor);
int  buscarNaArvore(No *raiz, int valor, long long *comparacoes);
long long alturaArvore(No *raiz);
void liberarArvore(No *raiz);
void exportarDot(No *raiz, const char *arquivo);

#endif
