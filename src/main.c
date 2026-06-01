#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#define MKDIR(p) mkdir(p, 0755)
#endif

#include "buscas.h"
#include "arvore.h"

/* Limite para construção real de BST com dados ORDENADOS.
 * Com inserção em ordem, cada insert percorre toda a lista → O(n²).
 * Para n=1M ordenado isso levaria horas; limitamos a 10.000. */
#define MAX_BST_ORDENADO 10000

static void embaralhar(int *v, int n, unsigned seed) {
    srand(seed);
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = v[i]; v[i] = v[j]; v[j] = tmp;
    }
}

static void imprimir_separador(void) {
    printf("------------------------------------------------------------------\n");
}

static void executarExperimento(int n, int ordenado, FILE *csv) {
    const char *tipo = ordenado ? "Ordenados" : "Embaralhados";
    int bst_disponivel = (!ordenado || n <= MAX_BST_ORDENADO);

    printf("\n");
    imprimir_separador();
    printf("Experimento: n = %d | Dados: %s\n", n, tipo);
    if (ordenado && n > MAX_BST_ORDENADO)
        printf("  [BST ordenada O(n^2): limite pratico = %d, BST sera teorica]\n",
               MAX_BST_ORDENADO);
    imprimir_separador();

    int *vetor    = malloc((size_t)n * sizeof(int));
    int *vetOrdem = malloc((size_t)n * sizeof(int));
    if (!vetor || !vetOrdem) {
        printf("  ERRO: memoria insuficiente para n=%d\n", n);
        free(vetor); free(vetOrdem); return;
    }

    for (int i = 0; i < n; i++) vetor[i] = i + 1;
    if (!ordenado) embaralhar(vetor, n, 42);

    memcpy(vetOrdem, vetor, (size_t)n * sizeof(int));
    qsort(vetOrdem, n, sizeof(int), comparar);

    /* ---- BST (apenas quando viável) ---- */
    No *raiz = NULL;
    long long altura = (long long)n; /* valor teórico para ordenado degenerado */

    if (bst_disponivel) {
        printf("  Construindo BST...\n");
        clock_t t0 = clock();
        for (int i = 0; i < n; i++) raiz = inserirNaArvore(raiz, vetor[i]);
        double t_build = (double)(clock() - t0) / CLOCKS_PER_SEC;
        printf("  BST construida em %.3f s\n", t_build);

        t0 = clock();
        altura = alturaArvore(raiz);
        double t_alt = (double)(clock() - t0) / CLOCKS_PER_SEC;
        printf("  Altura da arvore: %lld  (calc. em %.3f s)\n", altura, t_alt);

        if (n <= 100) {
            char dotfile[128];
            snprintf(dotfile, sizeof(dotfile), "resultados/arvore_%d_%s.dot",
                     n, ordenado ? "ord" : "emb");
            exportarDot(raiz, dotfile);
            printf("  Arvore exportada: %s\n", dotfile);
        }
    } else {
        /* Para BST ordenada grande, height = n (lista) */
        printf("  Altura da arvore (teorica): %lld\n", altura);
    }

    /*
     * Valores de busca:
     *   - ~10% do início
     *   - 50% (meio)
     *   - ~90% (próximo do fim)
     *   - inexistente (n+999)
     */
    int testVals[4];
    const char *descs[4] = { "inicio(10%)", "meio(50%)", "fim(90%)", "inexistente" };
    testVals[0] = vetOrdem[n / 10];
    testVals[1] = vetOrdem[n / 2];
    testVals[2] = vetOrdem[n - n / 10 - 1];
    testVals[3] = n + 999;

    printf("\n  %-14s %12s %10s  %12s %10s  %12s %10s\n",
           "Busca", "Seq.Comp", "Seq.Tempo", "Bin.Comp", "Bin.Tempo",
           "Arv.Comp", "Arv.Tempo");

    for (int t = 0; t < 4; t++) {
        int val = testVals[t];
        long long cs = 0, cb = 0, ca = 0;
        clock_t ini, fim_t;
        double ts, tb, ta;

        ini = clock(); buscaSequencial(vetor,   n, val, &cs); fim_t = clock();
        ts = (double)(fim_t - ini) / CLOCKS_PER_SEC;

        ini = clock(); buscaBinaria  (vetOrdem, n, val, &cb); fim_t = clock();
        tb = (double)(fim_t - ini) / CLOCKS_PER_SEC;

        if (bst_disponivel) {
            ini = clock(); buscarNaArvore(raiz, val, &ca); fim_t = clock();
            ta = (double)(fim_t - ini) / CLOCKS_PER_SEC;
        } else {
            /* Teórico para BST ordenada: depende da posição do valor */
            ca = (long long)val;   /* valor = posição na lista = # comparações */
            if (val > n) ca = n;  /* inexistente: percorre tudo */
            ta = -1.0;            /* não medido */
        }

        if (ta >= 0.0)
            printf("  %-14s %12lld  %.6fs  %12lld  %.6fs  %12lld  %.6fs\n",
                   descs[t], cs, ts, cb, tb, ca, ta);
        else
            printf("  %-14s %12lld  %.6fs  %12lld  %.6fs  %12lld  (teorico)\n",
                   descs[t], cs, ts, cb, tb, ca);

        fprintf(csv, "%d,%s,%d,%s,%lld,%.6f,%lld,%.6f,%lld,%s,%lld\n",
                n, tipo, val, descs[t],
                cs, ts, cb, tb, ca,
                (ta >= 0.0) ? "medido" : "teorico",
                altura);
    }

    liberarArvore(raiz);
    free(vetor);
    free(vetOrdem);
}

static void analiseTeorica1B(FILE *csv) {
    long long n = 1000000000LL;
    printf("\n");
    imprimir_separador();
    printf("Analise TEORICA: n = 1.000.000.000\n");
    printf("(execucao real inviavel — 1B nos = ~40 GB RAM; BST ordenada = O(n^2) insercao)\n");
    imprimir_separador();

    long long seq_fim  = n;
    long long bin_comp = (long long)ceil(log2((double)n)) + 1;
    long long h_ord    = n;
    long long h_emb    = (long long)(2.0 * log2((double)n));

    printf("\n  Dados ORDENADOS:\n");
    printf("    Altura BST (teorica)  : %lld  (arvore degenerada = lista)\n", h_ord);
    printf("    Busca seq. fim        : %lld comparacoes\n", seq_fim);
    printf("    Busca bin. fim        : %lld comparacoes  [ceil(log2(n))+1]\n", bin_comp);
    printf("    Busca BST  fim        : %lld comparacoes  (igual seq.)\n", h_ord);

    printf("\n  Dados EMBARALHADOS:\n");
    printf("    Altura BST (estimada) : ~%lld  [2*log2(n)]\n", h_emb);
    printf("    Busca seq. fim        : %lld comparacoes\n", seq_fim);
    printf("    Busca bin. fim        : %lld comparacoes  [ceil(log2(n))+1]\n", bin_comp);
    printf("    Busca BST  fim        : ~%lld comparacoes  (proporcional a altura)\n", h_emb);

    fprintf(csv, "%lld,Ordenados(T),meio,meio,%lld,N/A,%lld,N/A,%lld,teorico,%lld\n",
            n, seq_fim / 2, bin_comp, h_ord / 2, h_ord);
    fprintf(csv, "%lld,Embaralhados(T),meio,meio,%lld,N/A,%lld,N/A,%lld,teorico,%lld\n",
            n, seq_fim / 2, bin_comp, h_emb / 2, h_emb);
}

int main(void) {
    MKDIR("resultados");

    FILE *csv = fopen("resultados/resultados.csv", "w");
    if (!csv) { perror("fopen resultados/resultados.csv"); return 1; }

    fprintf(csv, "Tamanho,Tipo,Valor,Posicao,Seq_Comp,Seq_Tempo,"
                 "Bin_Comp,Bin_Tempo,Arv_Comp,Arv_Status,Altura\n");

    /* Experimentos 1 e 2 — n = 100 */
    executarExperimento(100, 1, csv);
    executarExperimento(100, 0, csv);

    /* Experimentos 3 e 4 — n = 1.000.000 */
    executarExperimento(1000000, 1, csv);
    executarExperimento(1000000, 0, csv);

    /* Experimentos 5 e 6 — n = 1.000.000.000 (análise teórica) */
    analiseTeorica1B(csv);

    fclose(csv);
    printf("\nResultados salvos em: resultados/resultados.csv\n");
    printf("Para gerar os graficos: python graficos/gerar_graficos.py\n");
    return 0;
}
