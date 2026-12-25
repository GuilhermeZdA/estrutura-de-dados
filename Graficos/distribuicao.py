import pandas as pd
import matplotlib.pyplot as plt

dados = pd.read_csv("dados.csv")

# Selecionar um cenário específico
cenario = dados[
    (dados["tamanho"] == 100) &
    (dados["tipo_entrada"] == "aleatorio") &
    (dados["criterio_ordenacao"] == "data") &
    (dados["sentido_ordenacao"] == "crescente")
]

# Separar os tempos de cada algoritmo
algoritmos = cenario["algoritmo"].unique()

tempos = []

for algoritmo in algoritmos:
    resultado = cenario[
        cenario["algoritmo"] == algoritmo
    ]

    tempos.append(resultado["tempo"].values)

plt.figure(figsize=(10, 6))

# Guarde o retorno do boxplot na variável 'box'
box = plt.boxplot(
    tempos,
    tick_labels=algoritmos,
    patch_artist=True,
    boxprops=dict(facecolor="#DCE8F5", edgecolor="#2B5C8F", linewidth=1.2),
    medianprops=dict(color="#D95F02", linewidth=2),
    whiskerprops=dict(color="#2B5C8F"),
    capprops=dict(color="#2B5C8F"),
)

# Adiciona o valor da mediana acima de cada caixa
for i, mediana in enumerate(box["medians"]):
    valor_mediana = mediana.get_ydata()[0]
    topo_haste = box["caps"][2 * i + 1].get_ydata()[0]  # Pega altura máxima do bigode
    
    plt.text(
        i + 1,                      # Posição no eixo X (1, 2, 3...)
        topo_haste + 0.015,         
        f"{valor_mediana:.2f} ms",  
        ha="center",
        va="bottom",
        fontsize=9,
        fontweight="bold",
        color="#333333"
    )

ymin, ymax = plt.ylim()
plt.ylim(ymin, ymax * 1.1)


plt.title("Distribuição dos tempos de execução")
plt.xlabel("Algoritmos")
plt.ylabel("Tempo de execução (ms)")
plt.grid(axis="y", linestyle="--", alpha=0.5)
plt.tight_layout()
plt.show()