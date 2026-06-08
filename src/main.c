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

void executarExperimento(int n, int ordenado, FILE *csv) {
    const char *tipo = ordenado ? "Ordenados" : "Embaralhados";

    printf("\n=== n = %d | %s ===\n", n, tipo);

    int *vetor    = malloc(n * sizeof(int));
    int *vetOrdem = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) vetor[i] = i + 1;
    if (!ordenado) embaralhar(vetor, n);

    for (int i = 0; i < n; i++) vetOrdem[i] = vetor[i];
    qsort(vetOrdem, n, sizeof(int), comparar);

    /* BST ordenada com n grande: insercao em O(n^2), inviavel na pratica */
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

        fprintf(csv, "%d,%s,%s,%d,%d,%d,%s,%d\n",
                n, tipo, desc[t], cs, cb, ca,
                raiz ? "medido" : "teorico", altura);
    }

    liberarArvore(raiz);
    free(vetor);
    free(vetOrdem);
}

void analiseTeorica1B(FILE *csv) {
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

    fprintf(csv, "%lld,Ordenados(T),fim,%lld,%d,%lld,teorico,%lld\n", n, n, bin, n, n);
    fprintf(csv, "%lld,Embaralhados(T),fim,%lld,%d,%d,teorico,%d\n",  n, n, bin, h, h);
}

int main(void) {
    FILE *csv = fopen("resultados/resultados.csv", "w");
    if (csv == NULL) {
        printf("Erro ao abrir resultados/resultados.csv\n");
        return 1;
    }

    fprintf(csv, "Tamanho,Tipo,Posicao,Seq_Comp,Bin_Comp,Arv_Comp,Arv_Status,Altura\n");

    executarExperimento(100,     1, csv);
    executarExperimento(100,     0, csv);
    executarExperimento(1000000, 1, csv);
    executarExperimento(1000000, 0, csv);
    analiseTeorica1B(csv);

    fclose(csv);
    printf("\nResultados salvos em: resultados/resultados.csv\n");
    return 0;
}
