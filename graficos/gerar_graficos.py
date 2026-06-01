"""
Gera os dois graficos obrigatorios da SA2:
  1. grafico_comparacoes.png  — comparacoes por algoritmo (n=1M)
  2. grafico_altura_arvore.png — altura da BST por configuracao
"""

import csv
import os
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

CSV_PATH = os.path.join("resultados", "resultados.csv")
OUT_DIR  = "resultados"

# ── Leitura ────────────────────────────────────────────────────────────────
rows = []
with open(CSV_PATH, newline="", encoding="utf-8") as f:
    for row in csv.DictReader(f):
        rows.append(row)

# ── Grafico 1: Comparacoes por algoritmo (n = 1.000.000, dados reais) ─────
milhao = [r for r in rows if r["Tamanho"] == "1000000"]

labels   = [f"{r['Tipo']}\n{r['Posicao']}" for r in milhao]
seq_vals = [int(r["Seq_Comp"]) for r in milhao]
bin_vals = [int(r["Bin_Comp"]) for r in milhao]
arv_vals = [int(r["Arv_Comp"]) for r in milhao]
arv_est  = [r.get("Arv_Status", "medido") == "teorico" for r in milhao]

x     = list(range(len(labels)))
width = 0.25

fig, ax = plt.subplots(figsize=(15, 6))
ax.bar([i - width for i in x], seq_vals, width,
       label="Busca Sequencial", color="#e74c3c", alpha=0.85)
ax.bar(x, bin_vals, width,
       label="Busca Binaria",    color="#2980b9", alpha=0.85)

# BST: barra solida se medido, hachurada se teorico
for i, (v, est) in enumerate(zip(arv_vals, arv_est)):
    hatch = "//" if est else None
    ax.bar(i + width, v, width,
           color="#27ae60", alpha=0.85, hatch=hatch,
           label=("Busca BST (teorico)" if est else "Busca BST") if i == 0 else None)

ax.set_yscale("log")
ax.set_title("Comparacoes por Algoritmo  (n = 1.000.000)", fontsize=14, pad=12)
ax.set_xlabel("Tipo de Dados / Posicao Buscada", fontsize=11)
ax.set_ylabel("Numero de Comparacoes (escala logaritmica)", fontsize=11)
ax.set_xticks(x)
ax.set_xticklabels(labels, fontsize=8)
ax.legend(fontsize=10)
ax.grid(axis="y", alpha=0.3)
plt.tight_layout()
out1 = os.path.join(OUT_DIR, "grafico_comparacoes.png")
plt.savefig(out1, dpi=150)
plt.close()
print(f"Salvo: {out1}")

# ── Grafico 2: Altura da arvore BST por configuracao ──────────────────────
seen   = {}
config = []

for r in rows:
    if "(T)" in r["Tipo"]:
        continue
    key = (int(r["Tamanho"]), r["Tipo"])
    if key not in seen:
        seen[key] = True
        config.append((int(r["Tamanho"]), r["Tipo"], int(r["Altura"])))

config.sort(key=lambda c: (c[0], c[1]))

bar_labels = [f"n={c[0]:,}\n{c[1]}" for c in config]
heights    = [c[2] for c in config]
colors     = ["#e74c3c" if "Ordenados" in c[1] else "#2ecc71" for c in config]
hatches    = ["//" if "Ordenados" in c[1] and c[0] > 10000 else None for c in config]

fig2, ax2 = plt.subplots(figsize=(10, 6))
bars = []
for label, h, color, hatch in zip(bar_labels, heights, colors, hatches):
    bar = ax2.bar(label, h, color=color, alpha=0.85, edgecolor="white", hatch=hatch)
    bars.append(bar)

ax2.set_yscale("log")
ax2.set_title("Altura da Arvore BST por Configuracao", fontsize=14, pad=12)
ax2.set_xlabel("Tamanho e Tipo de Insercao", fontsize=11)
ax2.set_ylabel("Altura da Arvore (escala logaritmica)", fontsize=11)

from matplotlib.patches import Patch
legend_elements = [
    Patch(facecolor="#e74c3c", alpha=0.85, label="Dados Ordenados"),
    Patch(facecolor="#e74c3c", alpha=0.85, hatch="//", label="Dados Ordenados (teorico)"),
    Patch(facecolor="#2ecc71", alpha=0.85, label="Dados Embaralhados"),
]
ax2.legend(handles=legend_elements, fontsize=10, loc="upper left")

for bar_container, h in zip(bars, heights):
    for rect in bar_container:
        ax2.text(rect.get_x() + rect.get_width() / 2.0,
                 rect.get_height() * 1.05,
                 f"{h:,}", ha="center", va="bottom", fontsize=9)

ax2.grid(axis="y", alpha=0.3)
plt.tight_layout()
out2 = os.path.join(OUT_DIR, "grafico_altura_arvore.png")
plt.savefig(out2, dpi=150)
plt.close()
print(f"Salvo: {out2}")
