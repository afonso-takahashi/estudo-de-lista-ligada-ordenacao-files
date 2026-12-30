#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 30

struct lista{
    int num;
    struct lista *prox;
    struct lista *ant;
};
typedef struct lista Lista;

//funções da lista ligada
int lista_vazia(Lista *lista);
void mostra_lista(Lista *lista);
void free_lista(Lista *lista);
void mostra_inversa(Lista *lista);
void insere(Lista *lst);

//funções de ordenação
void vira_vetor(Lista *lista, FILE *arq);
void bubble_sort(int vet[]);
void troca(int *n1, int *n2);

//funções de ordenação
void olha_bin(FILE *arq, Lista *lst);

int main()
{
    FILE *arq;
    Lista *lst;
    int i, num, escolha = 0;

    arq = fopen("teste.bin", "w+b");

    if(arq == NULL)
    {
        perror("ERRO: ");
        return 1;
    }

    lst = malloc(sizeof(Lista));

    lst->prox = NULL;
    lst->ant = NULL;

    srand(time(NULL));

    lst->num = rand() % 99;

    if(lista_vazia(lst) == 1)
    {
        printf("ERRO: LISTA VAZIA\n");
        return 1;
    }

    for(i = 0; i < N - 1; i++)
    {
        insere(lst);
    }

    printf("LISTA LIGADA - NORMAL\n");
    mostra_lista(lst);

    printf("\nLISTA LIGADA - INVERSA\n");
    mostra_inversa(lst);

    printf("\nLISTA LIGADA - ORDENADA\n");
    vira_vetor(lst, arq);

    printf("\nDeseja Ver o Conteudo Salvo no Arquivo Binario? \nDigite [1] Para Sim\n");
    scanf("%d", &escolha);

    if(escolha == 1)
    {
        printf("--------------------\n");
        olha_bin(arq, lst);
    }
    else
    {
        printf("A Resposta foi Nao\n Fechando...\n");
    }

    fclose(arq);
    return 0;
}

int lista_vazia(Lista *lst)
{
    if(lst == NULL)
    {
        return 1;
    }
    return 0;
}

void insere(Lista *lst)
{
    Lista *novo;

    novo = malloc(sizeof(Lista));

    novo->prox = lst->prox;

    novo->ant = lst;

    novo->num = rand() % 99;

    if(lst->prox != NULL)
    {
        lst->prox->ant = novo;
    }

    lst->prox = novo;
}

void mostra_lista(Lista *lst)
{
    int cont = 0;
    while(lst != NULL)
    {
        printf("%.2d ", lst->num);

        if(cont % 5 == 0)
            printf("\n");
        lst = lst->prox;
        cont++;
    }
}

void mostra_inversa(Lista *lst)
{
    int cont = 0;
    Lista *fim;

    while(lst!= NULL)
    {
        fim = lst;
        lst = lst->prox;
    }

    while(fim != NULL)
    {
        printf("%.2d ", fim->num);

        if(cont % 5 == 0)
            printf("\n");

        fim = fim->ant;
        cont++;
    }
}

void free_lista(Lista *lst)
{
    Lista *aux;

    while(lst != NULL)
    {
        aux = lst->prox;
        free(lst);
        lst = aux;
    }
}
void vira_vetor(Lista *lst, FILE *arq)
{
    int vetor[N], i = 0;
    Lista *aux;

    aux = lst;

    while(aux != NULL && i < N)
    {
        vetor[i] = aux->num;
        aux = aux->prox;
        i++;
    }

    bubble_sort(vetor);
    i = 0;
    aux = lst;

    while(aux != NULL && i < N)
    {
        aux->num = vetor[i];
        fwrite(&aux->num, sizeof(int), 1, arq);
        aux = aux->prox;
        i++;
    }

    mostra_lista(lst);
}

void bubble_sort(int vet[])
{
    int i, k;

    for(i = 0; i < N - 1; i++)
    {
        for(k = 0; k < N - 1 - i; k++)
        {
            if(vet[k] > vet[k + 1])
                troca(&vet[k], &vet[k + 1]);
        }
    }
}

void troca(int *n1, int *n2)
{
    int aux;

    aux = *n1;
    *n1 = *n2;
    *n2 = aux;
}

void olha_bin(FILE *arq, Lista *lst)
{
    size_t lidos = 0;
    int val, cont = 0;

    rewind(arq);
    while((lidos = fread(&val ,sizeof(int), 1, arq)) > 0)
    {
        printf("%d ", val);

        if(cont % 5 == 0)
            printf("\n");

    cont++;
    }
}
