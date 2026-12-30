#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 20

struct lista{
    int num;
    struct lista *prox;
    struct lista *ant;
};

typedef struct lista LL;

int lista_vazia(LL *list);
void libera_lista(LL *lst);
void insere_lista(LL *lista);
void mostra_lista(LL *lista);
void transforma_emvetor(LL *lista);

//ordenação
void merge_sort(int vet[], int inicio, int fim);
void intercala_vet(int vet[], int inicio, int meio, int fim);

int main()
{
    LL *lista;
    int i;

    lista = malloc(sizeof(LL));
    srand(time(NULL));

    lista->prox = NULL;
    lista->ant = NULL;
    lista->num = rand() % 100;

    for(i = 0; i < N; i++)
    {
        insere_lista(lista);
    }

    if(lista_vazia(lista->prox) == 1)
    {
        free(lista);
        printf("ERRO\n");
        return 1;
    }
    mostra_lista(lista->prox);
    transforma_emvetor(lista->prox);
    printf("VERSAO ORDENADA: \n");
    mostra_lista(lista->prox);

    libera_lista(lista);
    return 0;
}

int lista_vazia(LL *list)
{
    if(list == NULL)
    {
        return 1;
    }
    return 0;
}

void insere_lista(LL *lista)
{
    LL *novo;

    novo = malloc(sizeof(LL));

    novo->prox = lista->prox;
    novo->ant = lista;

    novo->num = rand() % 100;

    if(lista->prox != NULL)
    {
        lista->prox->ant = novo;
    }

    lista->prox = novo;
}

void mostra_lista(LL *lista)
{
    while(lista != NULL)
    {
        printf("%d\n", lista->num);
        lista = lista->prox;
    }
}

void libera_lista(LL *lst)
{
    LL *ancora;
    while(lst != NULL)
    {
        ancora = lst->prox;
        free(lst);
        lst = ancora;
    }
}

void transforma_emvetor(LL *lista)
{
    int vet[N], i = 0;
    LL *atual;
    atual = lista;

    while(atual != NULL && i < N)
    {
        vet[i] = atual->num;
        i++;
        atual = atual->prox;
    }

    merge_sort(vet, 0, N - 1);

    i = 0;
    while(lista != NULL && i < N)
    {
        lista->num = vet[i];
        i++;
        lista = lista->prox;
    }
}

void merge_sort(int vet[], int inicio, int fim)
{
    int meio = 0;

    if(inicio >= fim)
        return;

    meio = inicio + (fim - inicio)/ 2;

    merge_sort(vet, inicio, meio);
    merge_sort(vet, meio + 1, fim);

    intercala_vet(vet, inicio, meio, fim);
}

void intercala_vet(int vet[], int inicio, int meio, int fim)
{
    int aux[N], k = 0, i = inicio, j = meio + 1;

    while(i <= meio && j <= fim)
    {
        if(vet[i] <= vet[j])
        {
            aux[k++] = vet[i++];
        }
        else
        {
            aux[k++] = vet[j++];
        }
    }


    while(i <= meio)
    {
        aux[k++] = vet[i++];
    }
    while(fim >= j)
    {
        aux[k++] = vet[j++];
    }

    for(i = 0, k = 0; i < fim - inicio + 1; i++, k++)
    {
        vet[inicio + k] = aux[k];
    }
}
