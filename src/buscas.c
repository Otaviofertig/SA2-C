#include "buscas.h"

int buscaSequencial(int *vetor, int tamanho, int valor, long long *comparacoes) {
    *comparacoes = 0;
    for (int i = 0; i < tamanho; i++) {
        (*comparacoes)++;
        if (vetor[i] == valor) return i;
    }
    return -1;
}

int buscaBinaria(int *vetor, int tamanho, int valor, long long *comparacoes) {
    *comparacoes = 0;
    int esq = 0, dir = tamanho - 1;
    while (esq <= dir) {
        (*comparacoes)++;
        int meio = esq + (dir - esq) / 2;
        if (vetor[meio] == valor) return meio;
        if (vetor[meio] < valor) esq = meio + 1;
        else dir = meio - 1;
    }
    return -1;
}

/* Comparador para qsort — sem risco de overflow por subtração */
int comparar(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}
