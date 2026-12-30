#include <stdio.h>
#include <stdlib.h>

//criação da estrutura da lista ligada
struct celula
{
    int cont;
    struct celula *prox;
};
typedef struct celula Celula;

//protótipos
int lista_vazia(Celula *ll);
void insere_primeiro_val(Celula *ll, int num);
void insere_outros(Celula *ll, int num);

int main()
{
    Celula *lista;
    int num;
    //alocando memória para a lista ligada
    lista = malloc(sizeof(Celula));

    //aqui diz que o conteúdo apontado pelo próximo elemento da lista é NULL
    lista->prox = NULL;

    //Mostrar que a lista começa vazia
    if(lista_vazia(lista) == 0)
    {
        return 1;
    }

    printf("DIGITE UM VALOR INTEIRO: ");
    scanf("%d", &num);

    insere_primeiro_val(lista, num);

    //quer dizer que: a lista esta apontando para o conteúdo da inserção que acabou de ser feita
    printf("NUMERO %d INSERIDO", lista->prox->cont);

    free(lista);
    return 0;
}

int lista_vazia(Celula *ll)
{
    //confirma a lista vazia
    if(ll->prox == NULL)
    {
        return 1;
    }
    return 0;
}

void insere_primeiro_val(Celula *ll, int num)
{
    //cria o próximo elemento da lista
    Celula *nova;

    nova = malloc(sizeof(Celula));

    //o conteudo dessa celula vai receber o parametro num
    nova->cont = num;
    //o próximo conteudo dessa nova celula vai apontar para o que a cabeça estava apontando
    nova->prox = ll->prox;
    //a cabeça esta apontando o novo conteudo
    ll->prox = nova;
}
