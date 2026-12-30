#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 15

struct celula{
    int num;
    struct celula *prox;
    struct celula *ant;
};
typedef struct celula Cel;

int lista_vazia(Cel *ll);
void libera_lista(Cel *ll);
void coloca_valor(Cel *ll, int num);
void printa_valor(Cel *ll);

//ordenação
void transforma_vet(Cel *ll);
void quick_sort(int vet[], int inicio, int fim);
int particionar(int vet[], int inicio, int fim);
void troca(int *n1, int *n2);

int main()
{
    Cel *celu;
    int i, val;

    celu = malloc(sizeof(Cel));
    srand(time(NULL));

    celu->prox = NULL;
    celu->ant = NULL;

    celu->num = rand() % 50;

    if (lista_vazia(celu) == 1)
    {
        perror("ERRO: ");
        free(celu);
        return 1;
    }

    for(i = 0; i < N - 1; i++)
    {
        val = rand() % 50;
        coloca_valor(celu, val);
    }
    printa_valor(celu);

    transforma_vet(celu);

    libera_lista(celu);

    return 0;
}

int lista_vazia(Cel *ll)
{
    if(ll != NULL)
    {
        return 0;
    }
    return 1;
}

void libera_lista(Cel *ll)
{
    Cel *aux;

    while(ll != NULL)
    {
        aux = ll->prox;
        free(ll);
        ll = aux;
    }
}

void coloca_valor(Cel *ll, int num)
{
    Cel *novo;

    novo = malloc(sizeof(Cel));

    novo->prox = ll->prox;

    novo->ant = ll;

    novo->num = num;

    if(ll->prox != NULL)
    {
        ll->prox->ant = novo;
    }

    ll->prox = novo;
}

void printa_valor(Cel *ll)
{
    int cont = 0;
    while(ll != NULL)
    {
        printf("%.2d ", ll->num);
        cont++;
        if(cont % 4 == 0)
        {
            printf("\n");
        }
        ll = ll->prox;
    }
}

void transforma_vet(Cel *ll)
{
    int i = 0, vet[N];
    Cel *aux;

    aux = ll;

    while(aux != NULL && i < N)
    {
        vet[i] = aux->num;
        i++;

        aux = aux->prox;
    }

    quick_sort(vet, 0, N - 1);
    i = 0;

    aux = ll;

    while(i < N && ll != NULL)
    {
        aux->num = vet[i];
        aux = aux->prox;
        i++;
    }
    printf("\n---- Ordenado Por Quick Sort ----\n");
    printa_valor(ll);
}

void quick_sort(int vet[], int inicio, int fim)
{
    int pos;

    if (inicio < fim)
    {
        pos = particionar(vet, inicio, fim);

        quick_sort(vet, inicio, pos - 1);
        quick_sort(vet, pos, fim);
    }
}

int particionar(int vet[], int inicio, int fim)
{
    int pivo;

    pivo = vet[fim];

    while(inicio < fim)
    {
        while(inicio < fim && vet[inicio] <= pivo)
            inicio++;
        while(inicio < fim && vet[fim] > pivo)
            fim--;

        troca(&vet[inicio], &vet[fim]);
    }

    return inicio;
}

void troca(int *n1, int *n2)
{
    int aux;

    aux = *n1;
    *n1 = *n2;
    *n2 = aux;
}
