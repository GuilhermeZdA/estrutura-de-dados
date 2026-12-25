void insertion_sort(int *v, int n)
{
    int aux, j;
    // Percorre o vetor do segundo elemento até o último
    for (int i = 1; i < n; i++)
    {
        aux = v[i]; // Guarda o elemento que será inserido

        // Percorre os elementos à esquerda (ordenados) para encontrar o lugar do aux
        for (j = i - 1; j >= 0; j--)
        {
            // Se o elemento da esquerda for maior que o aux, "empurra" ele para a direita
            if (v[j] > aux)
            {
                v[j + 1] = v[j];
            }
            else
            {
                // Se encontrar um elemento menor ou igual, sai do loop interno
                break;
            }
        }
        // Coloca o aux na vaga que sobrou (j+1)
        v[j + 1] = aux;
    }
}