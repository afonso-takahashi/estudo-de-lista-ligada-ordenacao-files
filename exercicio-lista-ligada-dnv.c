#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

struct pessoa{
    char nome[MAX];
    int idade;
    struct pessoa *prox;
    struct pessoa *ant;
};

typedef struct pessoa Pessoa;

int lista_vazia(Pessoa *ps, FILE *arq);
void insere_pessoa(Pessoa *pessoa, char nome[], int idade);
void colocano_arq(FILE *arq, Pessoa *pessoa);
void libera_lista(Pessoa *ps);
void lendo_lista(Pessoa *ps);
void lendo_inverso(Pessoa *ps);
void seleciona(Pessoa *ps);

int main()
{
    FILE *arq;
    Pessoa *ps;
    int qtd, i, idade;
    char nome[MAX];

    arq = fopen("teste.txt", "w");

    if(arq == NULL)
    {
        perror("ERRO: ");
        return 1;
    }

    ps = malloc(sizeof(Pessoa));
    ps->prox = NULL;
    ps->ant = NULL;

    printf("Digite a Quantidade de Registros: ");
    scanf("%d", &qtd);

    for(i = 0; i <  qtd; i++)
    {
        printf("Digite um nome: ");
        scanf(" %49[^\n]", nome);
        printf("Digite Uma Idade: ");
        scanf("%d", &idade);
        insere_pessoa(ps, nome, idade);
    }

    if(lista_vazia(ps, arq) == 1)
    {
        printf("LISTA VAZIA\n");
        free(ps);
        fclose(arq);
        return 1;
    }

    colocano_arq(arq, ps->prox);
    lendo_lista(ps->prox);
    printf("\n");
    lendo_inverso(ps);

    seleciona(ps->prox);

    libera_lista(ps);
    fclose(arq);
    return 0;
}

int lista_vazia(Pessoa *ps, FILE *arq)
{
    if(ps->prox == NULL)
    {
        return 1;
    }
    return 0;
}

void insere_pessoa(Pessoa *pessoa, char nome[], int idade)
{
    Pessoa *nova;

    nova = malloc(sizeof(Pessoa));

    nova->prox = pessoa->prox;
    nova->ant = pessoa;

    strcpy(nova->nome, nome);
    nova->idade = idade;

    if(pessoa->prox != NULL)
    {
        pessoa->prox->ant = nova;
    }

    pessoa->prox = nova;
}

void colocano_arq(FILE *arq, Pessoa *pessoa)
{
    while(pessoa != NULL)
    {
        fprintf(arq, "NOME:%s\nIdade:%d\n", pessoa->nome, pessoa->idade);
        pessoa = pessoa->prox;
    }
}

void libera_lista(Pessoa *ps)
{
    Pessoa *ancora;
    while(ps != NULL)
    {
        ancora = ps->prox;
        free(ps);
        ps = ancora->prox;
    }
}

void lendo_lista(Pessoa *ps)
{
    while(ps != NULL)
    {
        printf("NOME: %s\nIDADE: %d\n", ps->nome, ps->idade);
        ps = ps->prox;
    }
}

void lendo_inverso(Pessoa *ps)
{
    Pessoa *fim;
    while(ps != NULL)
    {
        fim = ps;
        ps = ps->prox;
    }
    while(fim != NULL)
    {
        printf("NOME: %s\nIDADE: %d\n", fim->nome, fim->idade);
        fim = fim->ant;
        if(fim->ant == NULL)
        {
            return;
        }
    }
}

void seleciona(Pessoa *ps)
{
    int busc;

    printf("DIGITE A IDADE PARA PUXAR O REGISTRO: ");
    scanf("%d", &busc);

    while(ps != NULL)
    {
        if(ps->idade == busc)
        {
            printf("REGISTRO ENCONTRADO!\n");
            printf("NOME: %s\nIDADE: %d\n", ps->nome, ps->idade);
            return;
        }
        ps = ps->prox;
    }
    printf("REGISTRO NAO ENCONTRADO\n");
}
