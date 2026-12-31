#include "estrutura.c" 


typedef enum { POR_ID, POR_NOME, POR_PRECO, POR_DATA, POR_INSCRICOES } Criterio;
typedef enum { CRESCENTE, DECRESCENTE } Sentido;


typedef struct {
    long long comparacoes;
    long long movimentacoes; // troca conta como 1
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


Metricas bubble_sort(No *lista, Criterio criterio, Sentido sentido) {
    Metricas metricas = {0, 0};
    No *fim = NULL;
    int trocou;

    if (lista == NULL) {
        return metricas;
    }

    do {
        trocou = 0;
        No *atual = lista;

        while (atual->proximo != fim) {
            int resultado = comparar_eventos(&atual->evento, &atual->proximo->evento, criterio);
            metricas.comparacoes++;

            if (sentido == CRESCENTE ? resultado > 0 : resultado < 0) {
                Evento temporario = atual->evento;
                atual->evento = atual->proximo->evento;
                atual->proximo->evento = temporario;
                metricas.movimentacoes++;
                trocou = 1;
            }
            atual = atual->proximo;
        }
        fim = atual;
    } while (trocou);

    return metricas;
}