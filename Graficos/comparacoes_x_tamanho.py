import pandas as pd
import matplotlib.pyplot as plt

dados = pd.read_csv("dados.csv")

for algoritmo, grupo in dados.groupby("algoritmo"):

    plt.plot(
        grupo["tamanho"],
        grupo["comparacoes"],
        marker="o",
        label=algoritmo
    )

plt.title("Tamanho da entrada x Comparações")
plt.xlabel("Tamanho da entrada")
plt.ylabel("Comparações")

plt.legend()
plt.grid()

plt.show()