#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

No *criarNo(int valor) {
    No *n = malloc(sizeof(No));
    if (!n) return NULL;
    n->valor = valor;
    n->esq = n->dir = NULL;
    return n;
}

/* Inserção iterativa — evita estouro de pilha em árvores degeneradas */
No *inserirNaArvore(No *raiz, int valor) {
    No *novo = criarNo(valor);
    if (!novo) return raiz;
    if (!raiz) return novo;

    No *atual = raiz;
    while (1) {
        if (valor < atual->valor) {
            if (!atual->esq) { atual->esq = novo; break; }
            atual = atual->esq;
        } else if (valor > atual->valor) {
            if (!atual->dir) { atual->dir = novo; break; }
            atual = atual->dir;
        } else {
            free(novo); /* valor duplicado: ignora */
            break;
        }
    }
    return raiz;
}

/* Busca iterativa — evita estouro de pilha em árvores degeneradas */
int buscarNaArvore(No *raiz, int valor, long long *comparacoes) {
    *comparacoes = 0;
    No *atual = raiz;
    while (atual) {
        (*comparacoes)++;
        if (valor == atual->valor) return 1;
        atual = (valor < atual->valor) ? atual->esq : atual->dir;
    }
    return 0;
}

/*
 * Altura iterativa via DFS com pilha explícita.
 * Usa O(altura) de memória — O(1) para árvore degenerada (lista),
 * O(log n) para árvore balanceada.
 */
long long alturaArvore(No *raiz) {
    if (!raiz) return 0;

    typedef struct { No *no; long long prof; } Frame;

    long long cap = 64, topo = 0, max_prof = 0;
    Frame *pilha = malloc(sizeof(Frame) * (size_t)cap);
    if (!pilha) return -1;

    pilha[topo++] = (Frame){ raiz, 1 };

    while (topo > 0) {
        Frame f = pilha[--topo];
        if (f.prof > max_prof) max_prof = f.prof;

        if (f.no->esq || f.no->dir) {
            if (topo + 2 > cap) {
                cap *= 2;
                Frame *tmp = realloc(pilha, sizeof(Frame) * (size_t)cap);
                if (!tmp) { free(pilha); return max_prof; }
                pilha = tmp;
            }
            if (f.no->dir) pilha[topo++] = (Frame){ f.no->dir, f.prof + 1 };
            if (f.no->esq) pilha[topo++] = (Frame){ f.no->esq, f.prof + 1 };
        }
    }
    free(pilha);
    return max_prof;
}

/* Liberação iterativa via DFS com pilha explícita */
void liberarArvore(No *raiz) {
    if (!raiz) return;

    long long cap = 64, topo = 0;
    No **pilha = malloc(sizeof(No *) * (size_t)cap);
    if (!pilha) return;

    pilha[topo++] = raiz;
    while (topo > 0) {
        No *cur = pilha[--topo];
        if (cur->esq || cur->dir) {
            if (topo + 2 > cap) {
                cap *= 2;
                No **tmp = realloc(pilha, sizeof(No *) * (size_t)cap);
                if (!tmp) { free(pilha); return; }
                pilha = tmp;
            }
            if (cur->dir) pilha[topo++] = cur->dir;
            if (cur->esq) pilha[topo++] = cur->esq;
        }
        free(cur);
    }
    free(pilha);
}

/* Exporta a árvore no formato DOT para visualização com Graphviz */
void exportarDot(No *raiz, const char *arquivo) {
    if (!raiz) return;
    FILE *f = fopen(arquivo, "w");
    if (!f) return;

    fprintf(f, "digraph Arvore {\n");
    fprintf(f, "    node [shape=circle fontsize=10];\n");

    /* BFS — fila de tamanho fixo suficiente para árvores pequenas */
    No **fila = malloc(sizeof(No *) * 8192);
    if (!fila) { fclose(f); return; }

    int ini = 0, fim = 0;
    fila[fim++] = raiz;

    while (ini < fim && fim < 8190) {
        No *cur = fila[ini++];
        if (cur->esq) {
            fprintf(f, "    %d -> %d;\n", cur->valor, cur->esq->valor);
            fila[fim++] = cur->esq;
        }
        if (cur->dir) {
            fprintf(f, "    %d -> %d;\n", cur->valor, cur->dir->valor);
            fila[fim++] = cur->dir;
        }
    }

    fprintf(f, "}\n");
    free(fila);
    fclose(f);
}
