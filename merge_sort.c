#include "estrutura.c"


typedef enum { POR_ID, POR_NOME, POR_PRECO, POR_DATA, POR_INSCRICOES } Criterio;
typedef enum { CRESCENTE, DECRESCENTE } Sentido;

typedef struct {
    long long comparacoes;
    long long movimentacoes;
} Metricas;

// Converte "DD/MM/AAAA" em AAAAMMDD
static long chave_data(const char *data) {
    int dia, mes, ano;
    if (sscanf(data, "%d/%d/%d", &dia, &mes, &ano) != 3) {
        return 0;
    }
    return ano * 10000L + mes * 100L + dia;
}

static int comparar_eventos(const Evento *a, const Evento *b, Criterio criterio) {
    switch (criterio) {
        case POR_ID:
            return (a->id > b->id) - (a->id < b->id);
        case POR_NOME:
            return strcmp(a->nome, b->nome);
        case POR_PRECO:
            return (a->preco > b->preco) - (a->preco < b->preco);
        case POR_DATA: {
            long da = chave_data(a->data), db = chave_data(b->data);
            return (da > db) - (da < db);
        }
        case POR_INSCRICOES:
            return (a->inscricoes > b->inscricoes) - (a->inscricoes < b->inscricoes);
    }
    return 0;
}


static No* intercalar(No *a, No *b, Criterio criterio, Sentido sentido, Metricas *metricas) {
    No *inicio = NULL;
    No **fim = &inicio; // ponteiro onde o proximo no sera ligado

    while (a != NULL && b != NULL) {
        int resultado = comparar_eventos(&a->evento, &b->evento, criterio);
        metricas->comparacoes++;

        if (sentido == CRESCENTE ? resultado <= 0 : resultado >= 0) {
            *fim = a;
            a = a->proximo;
        } else {
            *fim = b;
            b = b->proximo;
        }
        fim = &(*fim)->proximo;
        metricas->movimentacoes++;
    }

    *fim = (a != NULL) ? a : b;
    return inicio;
}

// Divide a lista ao meio
static No* dividir_e_ordenar(No *inicio, int tamanho, Criterio criterio, Sentido sentido, Metricas *metricas) {
    if (tamanho < 2) {
        return inicio;
    }

    int metade = tamanho / 2;
    No *ultimo_esquerda = inicio;
    for (int i = 1; i < metade; i++) {
        ultimo_esquerda = ultimo_esquerda->proximo;
    }

    No *direita = ultimo_esquerda->proximo;
    ultimo_esquerda->proximo = NULL; 

    No *a = dividir_e_ordenar(inicio, metade, criterio, sentido, metricas);
    No *b = dividir_e_ordenar(direita, tamanho - metade, criterio, sentido, metricas);

    return intercalar(a, b, criterio, sentido, metricas);
}


Metricas merge_sort(No **lista, Criterio criterio, Sentido sentido) {
    Metricas metricas = {0, 0};
    int tamanho = 0;

    for (No *atual = *lista; atual != NULL; atual = atual->proximo) {
        tamanho++;
    }

    *lista = dividir_e_ordenar(*lista, tamanho, criterio, sentido, &metricas);
    return metricas;
}