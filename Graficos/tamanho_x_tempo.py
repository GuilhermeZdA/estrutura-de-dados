import pandas as pd
import matplotlib.pyplot as plt

dados = pd.read_csv("dados.csv")

for algoritmo, grupo in dados.groupby("algoritmo"):

    plt.plot(
        grupo["tamanho"],
        grupo["tempo"],
        marker="o",
        label=algoritmo
    )

plt.title("Tamanho da entrada x Tempo")
plt.xlabel("Tamanho da entrada")
plt.ylabel("Tempo (ms)")

plt.legend()
plt.grid()

plt.show()