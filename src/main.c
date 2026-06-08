#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "buscas.h"
#include "arvore.h"

void embaralhar(int *v, int n) {
    srand(42);
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = v[i];
        v[i] = v[j];
        v[j] = tmp;
    }
}

void executarExperimento(int n, int ordenado) {
    const char *tipo = ordenado ? "Ordenados" : "Embaralhados";

    printf("\n=== n = %d | %s ===\n", n, tipo);

    int *vetor    = malloc(n * sizeof(int));
    int *vetOrdem = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) vetor[i] = i + 1;
    if (!ordenado) embaralhar(vetor, n);

    for (int i = 0; i < n; i++) vetOrdem[i] = vetor[i];
    qsort(vetOrdem, n, sizeof(int), comparar);

    No *raiz = NULL;
    int altura = n;

    if (!ordenado || n <= 1000) {
        for (int i = 0; i < n; i++)
            raiz = inserirNaArvore(raiz, vetor[i]);
        altura = alturaArvore(raiz);
        printf("  Altura BST: %d\n", altura);
    } else {
        printf("  BST ordenada (n grande): altura teorica = n = %d\n", n);
    }

    int vals[4] = {
        vetOrdem[n / 10],
        vetOrdem[n / 2],
        vetOrdem[n - n / 10 - 1],
        n + 999
    };
    const char *desc[4] = { "inicio(10%)", "meio(50%)", "fim(90%)", "inexistente" };

    printf("\n  %-13s %10s  %10s  %10s\n", "Posicao", "Seq.Comp", "Bin.Comp", "Arv.Comp");

    for (int t = 0; t < 4; t++) {
        int cs = 0, cb = 0, ca = 0;
        buscaSequencial(vetor,    n, vals[t], &cs);
        buscaBinaria   (vetOrdem, n, vals[t], &cb);

        if (raiz != NULL) {
            buscarNaArvore(raiz, vals[t], &ca);
        } else {
            ca = (vals[t] <= n) ? vals[t] : n;
        }

        printf("  %-13s %10d  %10d  %10d%s\n",
               desc[t], cs, cb, ca, raiz ? "" : " (T)");
    }

    liberarArvore(raiz);
    free(vetor);
    free(vetOrdem);
}

void analiseTeorica1B(void) {
    printf("\n=== n = 1.000.000.000 (teorico) ===\n");
    printf("  Nao executado: 1 bilhao de nos exigiria ~40 GB de RAM.\n\n");

    long long n = 1000000000LL;
    int bin = (int)log2((double)n) + 1;
    int h   = (int)(2.0 * log2((double)n));

    printf("  ORDENADOS (BST = lista encadeada):\n");
    printf("    Sequencial (fim): %lld comparacoes\n", n);
    printf("    Binaria:          %d comparacoes  [log2(n)+1]\n", bin);
    printf("    BST (fim):        %lld comparacoes  (igual sequencial)\n", n);

    printf("\n  EMBARALHADOS:\n");
    printf("    Sequencial (fim): %lld comparacoes\n", n);
    printf("    Binaria:          %d comparacoes  [log2(n)+1]\n", bin);
    printf("    BST (fim):        ~%d comparacoes  [2*log2(n)]\n", h);
}

int main(void) {
    executarExperimento(100,     1);
    executarExperimento(100,     0);
    executarExperimento(1000000, 1);
    executarExperimento(1000000, 0);
    analiseTeorica1B();
    return 0;
}
