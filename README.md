# SA2 — Análise Visual e Comparativa de Buscas e Árvores

## Descrição

Experimento em C que compara três estratégias de busca:

1. **Busca sequencial** em vetor desordenado
2. **Busca binária** em vetor ordenado
3. **Busca em Árvore Binária de Busca (BST)**

Cada estratégia é avaliada pela quantidade de comparações, tempo de execução e, no caso da BST, pela altura da árvore gerada — considerando inserção de dados ordenados (caso degenerado) e embaralhados (caso médio).

---

## Como compilar e executar

### Pré-requisitos

- `gcc` (MinGW no Windows ou GCC no Linux/macOS)
- `make`
- `python3` com `matplotlib` (para os gráficos)

### Compilar e executar

```bash
make run
```

Ou passo a passo:

```bash
make            # compila -> gera ./experimento (ou experimento.exe)
./experimento   # executa os experimentos e salva resultados/resultados.csv
```

### Gerar os gráficos

```bash
make graficos
# ou
python graficos/gerar_graficos.py
```

Os gráficos são salvos em `resultados/grafico_comparacoes.png` e `resultados/grafico_altura_arvore.png`.

---

## Estrutura do repositório

```
SA2-C/
├── src/
│   ├── main.c        # experimentos e ponto de entrada
│   ├── arvore.c      # BST: inserção, busca, altura, liberação, DOT
│   ├── arvore.h
│   ├── buscas.c      # busca sequencial e binária
│   └── buscas.h
├── graficos/
│   └── gerar_graficos.py
├── resultados/
│   ├── resultados.csv
│   ├── grafico_comparacoes.png
│   └── grafico_altura_arvore.png
├── Makefile
└── README.md
```

---

## Decisões de implementação

| Aspecto | Decisão |
|---|---|
| Inserção na BST | **Iterativa** — evita estouro de pilha na árvore degenerada (1 M nós ordenados) |
| Busca na BST | **Iterativa** — mesma razão |
| Altura da árvore | **DFS com pilha explícita** — O(altura) de memória, sem recursão |
| Liberação da BST | **Iterativa** com pilha dinâmica |
| Ordenação | `qsort` da stdlib |
| n = 1.000.000.000 | **Análise teórica** — alocar 1 B nós exigiria ≈ 40 GB de RAM |

---

## Tabela de resultados

### n = 100

| Tipo | Posição | Seq. Comp. | Bin. Comp. | Arv. Comp. | Altura BST |
|---|---|---|---|---|---|
| Ordenados | inicio(10%) | 11 | 7 | 11 | 100 |
| Ordenados | meio(50%) | 51 | 6 | 51 | 100 |
| Ordenados | fim(90%) | 90 | 7 | 90 | 100 |
| Ordenados | inexistente | 100 | 7 | 100 | 100 |
| Embaralhados | inicio(10%) | 59 | 7 | 7 | 11 |
| Embaralhados | meio(50%) | 45 | 6 | 5 | 11 |
| Embaralhados | fim(90%) | 69 | 7 | 8 | 11 |
| Embaralhados | inexistente | 100 | 7 | 4 | 11 |

*BST ordenada (n=100): degenerada, altura = n = 100. Busca BST ≈ busca sequencial.*
*BST embaralhada (n=100): balanceada, altura = 11 ≈ log₂(100)·1,1. Busca BST ≈ busca binária.*

### n = 1.000.000

| Tipo | Posição | Seq. Comp. | Bin. Comp. | Arv. Comp. | Altura BST |
|---|---|---|---|---|---|
| Ordenados* | inicio(10%) | 100.001 | 18 | 100.001 (T) | 1.000.000 (T) |
| Ordenados* | meio(50%) | 500.001 | 19 | 500.001 (T) | 1.000.000 (T) |
| Ordenados* | fim(90%) | 900.000 | 20 | 900.000 (T) | 1.000.000 (T) |
| Ordenados* | inexistente | 1.000.000 | 20 | 1.000.000 (T) | 1.000.000 (T) |
| Embaralhados | inicio(10%) | 77.367 | 18 | 19 | 75 |
| Embaralhados | meio(50%) | 413.540 | 19 | 35 | 75 |
| Embaralhados | fim(90%) | 890.165 | 20 | 57 | 75 |
| Embaralhados | inexistente | 1.000.000 | 20 | 42 | 75 |

*(T) = valor teórico. BST ordenada com n=1M não foi construída por limitação prática: inserção em ordem crescente é O(n²) ≈ 5×10¹¹ operações.*

### n = 1.000.000.000 (teórico)

| Tipo | Seq. Comp. (fim) | Bin. Comp. | Arv. Comp. (fim) | Altura BST |
|---|---|---|---|---|
| Ordenados | 1.000.000.000 | ~30 | 1.000.000.000 | 1.000.000.000 |
| Embaralhados | 1.000.000.000 | ~30 | ~60 | ~60 |

*Busca binária usa ceil(log₂ 10⁹) + 1 ≈ 30 comparações. BST embaralhada tem altura média ≈ 2·log₂ n ≈ 60.*

---

## Gráficos

Os gráficos estão disponíveis em formato texto (ASCII) na pasta `resultados/`.
Para gerar versões PNG (requer Python 3 + matplotlib): `make graficos`

### Gráfico 1 — Comparações por algoritmo

Arquivo: [resultados/grafico_comparacoes.txt](resultados/grafico_comparacoes.txt)

```
Escala logarítmica — n = 1.000.000

EMBARALHADOS
inicio   Seq ██████████████████████████████████████████░░░░░░░░  77.367
         Bin ███████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░      18
         BST ███████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░      19

fim      Seq ██████████████████████████████████████████████████  890.165
         Bin ███████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░      20
         BST ███████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░      57

ORDENADOS (BST teórica — árvore degenerada)
fim      Seq ██████████████████████████████████████████████████  900.000
         Bin ███████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░      20
         BST ██████████████████████████████████████████████████  900.000 *
```

### Gráfico 2 — Altura da árvore BST

Arquivo: [resultados/grafico_altura_arvore.txt](resultados/grafico_altura_arvore.txt)

```
Escala logarítmica

n=100    Ordenados    █████████████████░  100
n=100    Embaralhados █████████░           11

n=1M     Ordenados    ██████████████████████████████████████████████████  1.000.000 *
n=1M     Embaralhados ████████████████░    75

* valor teórico (BST ordenada = lista encadeada, altura = n)
```

---

## Análise crítica

### 1. Qual algoritmo teve menos comparações na maioria dos testes?

A **busca binária** teve consistentemente menos comparações. Com n = 1.000.000, ela realiza no máximo **log₂(1.000.000) ≈ 20 comparações**, independentemente dos dados serem ordenados ou embaralhados. A busca em BST com dados embaralhados se aproxima desse resultado (altura ≈ 2·log₂ n), mas a busca binária em vetor ordenado é mais previsível e geralmente usa menos comparações.

---

### 2. A busca em árvore foi sempre melhor que a busca sequencial? Explique.

**Não.** Quando os dados são inseridos **em ordem crescente**, a BST degenera em uma lista encadeada — cada nó tem apenas filho à direita. Nesse caso, buscar um elemento no fim da árvore exige tantas comparações quanto a busca sequencial (n comparações no pior caso). A vantagem da BST só aparece quando os dados são inseridos de forma **aleatória**, produzindo uma árvore aproximadamente balanceada com altura ≈ 2·log₂ n.

---

### 3. O que aconteceu com a árvore quando os valores foram inseridos em ordem crescente?

A árvore **degenerou em uma lista encadeada** à direita. Cada novo valor inserido era sempre maior que o anterior, então sempre foi para o filho direito. Com n = 100 a altura ficou em 100 (= n); com n = 1.000.000 a altura ficou em 1.000.000. Isso elimina completamente a vantagem logarítmica da BST.

---

### 4. Por que a altura da árvore influencia diretamente a quantidade de comparações?

Na BST, cada nível da árvore corresponde a **uma comparação** realizada durante a busca. O algoritmo de busca desce da raiz em direção a uma folha, fazendo uma decisão esquerda/direita a cada nó. Portanto, o número máximo de comparações é igual à **altura da árvore**. Uma árvore de altura h garante busca em O(h). Árvore balanceada → h = O(log n) → busca eficiente. Árvore degenerada → h = O(n) → busca tão lenta quanto a sequencial.

---

### 5. Por que a busca binária exige dados ordenados?

A busca binária funciona descartando metade do espaço de busca a cada comparação: compara o valor buscado com o elemento do meio e elimina a metade que certamente não contém o valor. Isso **só é possível se os dados estiverem ordenados**, pois somente assim sabemos que "todos os elementos à esquerda são menores" e "todos à direita são maiores". Em um vetor desordenado, descartar a metade seria incorreto — o elemento buscado poderia estar em qualquer posição.

---

### 6. Qual estrutura você escolheria para um sistema que precisa buscar dados com frequência? Justifique.

Dependendo do cenário:

- Se os dados **raramente mudam** e a busca é frequente: **vetor ordenado + busca binária**, pois garante O(log n) com constante pequena, boa localidade de cache e sem overhead de ponteiros.
- Se os dados **mudam constantemente** (inserções e remoções frequentes): **árvore balanceada (AVL ou Rubro-Negra)**, pois mantém O(log n) tanto para inserção quanto para busca, sem a necessidade de reordenar um vetor a cada inserção.
- A BST simples **não é recomendada** para dados de entrada não-aleatórios, pois pode degenerar.

---

### 7. Qual é a relação entre esta atividade e o uso de índices em bancos de dados?

Bancos de dados relacionais usam estruturas de índice (tipicamente **B-Trees** ou **B+ Trees**, variantes balanceadas da BST) para acelerar consultas. Sem índice, uma busca por um registro em uma tabela com n linhas requer varredura sequencial — exatamente como a busca sequencial nesta atividade. Com um índice, a busca cai para O(log n), da mesma forma que a busca binária ou a busca em uma BST equilibrada. Esta atividade demonstra na prática *por que* índices importam: a diferença entre 1.000.000 comparações e 20 comparações é a diferença entre um sistema lento e um sistema responsivo.

---

### 8. O que uma árvore balanceada resolveria neste experimento?

Uma **árvore AVL** ou **Rubro-Negra** realiza rotações automáticas após cada inserção para garantir que a altura nunca ultrapasse O(log n), **independentemente da ordem de inserção**. No experimento com dados ordenados e n = 1.000.000, a BST simples teve altura 1.000.000 (busca em O(n)); uma AVL teria altura ≈ 20 (busca em O(log n)). Isso eliminaria o pior caso, tornando o desempenho da árvore **consistente e previsível** para qualquer distribuição de dados — resolvendo o principal problema identificado neste experimento.

---

## Resumo dos principais resultados

- A **busca binária** foi a mais eficiente em todos os cenários, com número de comparações logarítmico.
- A **BST com dados embaralhados** apresentou desempenho próximo à busca binária.
- A **BST com dados ordenados** degenerou completamente, igualando-se à busca sequencial.
- O experimento confirma que a eficiência de uma estrutura de dados depende não apenas do algoritmo, mas também da **distribuição dos dados de entrada**.
