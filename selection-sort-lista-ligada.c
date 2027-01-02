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

//protótipos
int lista_vazia(Cel *list);
void inserelista(Cel *list);
void mostra_lista(Cel *list);
void libera_lista(Cel *list);

void transforma_vet(Cel *list);

//protótipo
void selection_sort(int vet[]);
int menor_elemento(int vet[], int primeiro);
void troca(int *n1, int *n2);

int main()
{
    Cel *celula;
    int i;

    celula = malloc(sizeof(Cel));

        if(lista_vazia(celula) == 1)
        {
            perror("ERRO: ");
            return 1;
        }

    srand(time(NULL));
    celula->prox = NULL;
    celula->ant = NULL;
    celula->num = rand() % 99;

    for(i = 0; i < N - 1; i++)
    {
        inserelista(celula);
    }

    mostra_lista(celula);

    printf("\n --------- Lista Ordenada --------- \n");
    transforma_vet(celula);

    libera_lista(celula);
    return 0;
}

int lista_vazia(Cel *list)
{
    if(list == NULL)
        return 1;
    return 0;
}
void inserelista(Cel *list)
{
    Cel *novo;

    novo = malloc(sizeof(Cel));

    novo->prox = list->prox;
    novo->ant = list;

    novo->num = rand() % 99;

    if(list->prox != NULL)
    {
        list->prox->ant = novo;
    }

    list->prox = novo;
}

void mostra_lista(Cel *list)
{
    int cont = 1;
    while (list != NULL)
    {
        printf("%.2d ", list->num);
        if(cont % 6 == 0)
        {
            printf("\n");
        }
        list = list->prox;
        cont++;
    }
}
void libera_lista(Cel *list)
{
    Cel *aux;

    while(list != NULL)
    {
        aux = list->prox;
        free(list);
        list = aux;
    }

}


void transforma_vet(Cel *list)
{
    int vet[N], i = 0;
    Cel *aux;

    aux = list;

    while(aux != NULL && i < N)
    {
        vet[i] = aux->num;

        i++;
        aux = aux->prox;
    }

    i = 0;
    selection_sort(vet);

    aux = list;

    while(aux != NULL && i < N)
    {
        aux->num = vet[i];
        i++;
        aux = aux->prox;
    }

    mostra_lista(list);
}

void selection_sort(int vet[])
{
    int i, menor;

    for(i = 0; i < N; i++)
    {
        menor = menor_elemento(vet, i);
        troca(&vet[i], &vet[menor]);
    }
}

int menor_elemento(int vet[], int primeiro)
{
    int i, menor;

    menor = primeiro;

    for(i = primeiro; i < N; i++)
    {
        if(vet[i] < vet[menor])
            menor = i;
    }

    return menor;
}


void troca(int *n1, int *n2)
{
    int aux;
    aux = *n1;
    *n1 = *n2;
    *n2 = aux;
}
