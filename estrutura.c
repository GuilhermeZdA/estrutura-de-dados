#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura que representa um Evento
typedef struct {
    int id;
    char nome[50];
    int vagas_totais;
    int vagas_preenchidas;
    int inscricoes;
    float preco;
    char data[50];
} Evento;

typedef struct No {
    Evento evento;
    struct No *proximo;
} No;

// Procedimento para criar um nó
No* criar_no(Evento novo_evento) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo) {
        novo->evento = novo_evento;
        novo->proximo = NULL;
        return novo;
    }
    else {
        printf("Erro ao alocar memoria\n");
        exit(1);
    }
}

// Procediemento para buscar um Evento
No* buscar_evento(No *lista, int id) {
    while (lista != NULL)
    {
        if (lista->evento.id == id)
        {
            return lista;
        }
        
        lista = lista->proximo;
    }
    
    return NULL;
}

// Procedimento para inserir no início
void inserir_no_inicio(No **lista, Evento evento) {
    if (buscar_evento(*lista, evento.id) != NULL)
    {
        printf("ID já cadastrado.\n");
        return;
    }
    
    No *novo = criar_no(evento);


    novo->evento = evento;
    *lista = novo;
}

// Procedimento para inserir no final
void inserir_no_fim(No **lista, Evento evento) {
    if (buscar_evento(*lista, evento.id) != NULL)
    {
        printf("ID já cadastrado.\n");
        return;
    }

    No *aux, *novo = criar_no(evento);

    if (novo) {
        novo->evento = evento;
        novo->proximo = NULL; 

        // é o primeiro?
        if (*lista == NULL) {
            *lista = novo;
        }
        else {
            aux = *lista;
            while (aux->proximo != NULL)
            {
                aux = aux ->proximo;
            }
            aux->proximo = novo;
            
        }
    }
    else 
        printf("Erro ao alocar memoria\n");
 }

// Procedimento para inserir no meio
void inserir_no_meio(No **lista, Evento evento, int id_anterior) {
    if (buscar_evento(*lista, evento.id) != NULL)
    {
        printf("ID já cadastrado.\n");
        return;
    }

    No *aux = buscar_evento(*lista, id_anterior);

    if (aux == NULL) {
        printf("Evento anterior nao encontrado.\n");
        return;
    }

    No *novo = criar_no(evento);

    novo->proximo = aux->proximo;
    aux->proximo = novo;


}

// Procedimento de impressão
void imprimir(No *no) {
    printf("\tLista: \n");
    while (no)
    {
        printf("-----------------------------\n");
        printf("ID: %d\nEvento: %s\nData: %s\nVagas: %d/%d\nInscricoes: %d\nPreco: R$ %.2f\n",
            no->evento.id,
            no->evento.nome,
            no->evento.data,
            no->evento.vagas_preenchidas,
            no->evento.vagas_totais,
            no->evento.inscricoes,
            no->evento.preco);
        no = no->proximo;
    }   
}

// Procedimento para remover um nó
void remover_no(No **lista, int id) {
    if (*lista == NULL) {
        printf("Lista vazia\n");
        return;
    }

    No *atual = *lista;
    No *anterior = NULL;

    while (atual != NULL && atual->evento.id != id)
    {
        anterior = atual;
        atual = atual->proximo;
    }
    
    if (atual == NULL) {
        printf("Evento nao encontrado.\n");
        return;
    }

    if (anterior == NULL) {
        *lista = atual->proximo;
    }
    else {
        anterior->proximo = atual->proximo;
    }

    free(atual);
}


// Procedimento de linerar uma lista
void liberar_lista(No **lista) {
    No *atual = *lista;
    No *proximo_no;

    while (atual)
    {
        proximo_no = atual->proximo;
        free(atual);
        atual = proximo_no;
    }
    *lista = NULL;
}
