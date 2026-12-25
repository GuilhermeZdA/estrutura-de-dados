import pandas as pd
import matplotlib.pyplot as plt

dados = pd.read_csv("dados.csv")

for algoritmo, grupo in dados.groupby("algoritmo"):

    plt.plot(
        grupo["tamanho"],
        grupo["movimentacoes"],
        marker="o",
        label=algoritmo
    )

plt.title("Tamanho da entrada x Movimentações")
plt.xlabel("Tamanho da entrada")
plt.ylabel("Movimentações")

plt.legend()
plt.grid()

plt.show()