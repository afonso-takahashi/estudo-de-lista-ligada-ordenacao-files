#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 30

struct celula{
    int num;
    struct celula *prox;
    struct celula *ant;
};
typedef struct celula Cel;

int lista_vazia(Cel *lista);
void coloca_valor(Cel *lista, int numero);
void mostra_val(Cel *lista);
void free_lista(Cel *lista);
void transforma_vet(Cel *lista);

//merge
void merge_sort(int vet[], int inicio, int fim);
void intercalar(int vet[], int inicio, int meio, int fim);

int main()
{
    Cel *lista;
    int i, numero;

    lista = malloc(sizeof(Cel));

    if(lista_vazia(lista) == 1)
    {
        perror("ERRO:");
        return 1;
    }

    srand(time(NULL));

    lista->prox = NULL;
    lista->ant = NULL;
    lista->num = rand() % 100;

    for(i = 0; i < N - 1; i++)
    {
        numero = rand() % 100;
        coloca_valor(lista, numero);
    }

    mostra_val(lista);

    printf("\n---- ORDENADO POR MERGE SORT ----\n");
    transforma_vet(lista);

    free_lista(lista);

    return 0;
}

int lista_vazia(Cel *lista)
{
    if(lista == NULL)
    {
        return 1;
    }
    return 0;
}

void coloca_valor(Cel *lista, int numero)
{
    Cel *novo;

    novo = malloc(sizeof(Cel));

    novo->prox = lista->prox;
    novo->ant = lista;

    novo->num = numero;

    if(lista->prox != NULL)
    {
        lista->prox->ant = novo;
    }

    lista->prox = novo;
}
void mostra_val(Cel *lista)
{
    int cont = 0;
    while(lista != NULL)
    {
        cont++;
        printf("%.2d ", lista->num);
        if(cont % 5 == 0)
        {
            printf("\n");
        }
        lista = lista->prox;
    }
}
void free_lista(Cel *lista)
{
    Cel *aux;

    while(lista != NULL)
    {
        aux = lista->prox;
        free(lista);
        lista = aux;
    }
}

void transforma_vet(Cel *lista)
{
    int vet[N], i = 0;
    Cel *aux;

    aux = lista;

    while(aux != NULL)
    {
        vet[i] = aux->num;
        i++;
        aux = aux->prox;
    }

    merge_sort(vet, 0, N - 1);

    i = 0;

    aux = lista;
    while(i < N)
    {
        aux->num = vet[i];
        i++;
        aux = aux->prox;
    }
    mostra_val(lista);
}

//merge
void merge_sort(int vet[], int inicio, int fim)
{
    int meio;

    if(inicio < fim)
    {
        meio = (inicio + fim) / 2;

        merge_sort(vet, inicio, meio);
        merge_sort(vet, meio + 1, fim);

        intercalar(vet, inicio, meio, fim);
    }
}

void intercalar(int vet[], int inicio, int meio, int fim)
{
    int aux[N];
    int i = inicio, j = meio + 1, k = 0;

    while(i <= meio && j <= fim)
    {
        if(vet[i] <= vet[j])
        {
            aux[k] = vet[i];
            k++;
            i++;
        }
        else
        {
            aux[k] = vet[j];
            k++;
            j++;
        }
    }

    while(i <= meio)
    {
        aux[k] = vet[i];
        k++;
        i++;
    }
    while(j <= fim)
    {
        aux[k] = vet[j];
        k++;
        j++;
    }
    k = 0;

    for(i = inicio; i <= fim; i++, k++)
    {
        vet[i] = aux[k];
    }
}
