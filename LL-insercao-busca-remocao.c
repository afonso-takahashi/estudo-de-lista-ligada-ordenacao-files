#include <stdio.h>
#include <stdlib.h>

//estrutura da celula da lista;
struct celula
{
    int cont;
    struct celula *ant;
    struct celula *prox;
};
//precisa disso daqui pra conseguir colocar os ponteiros dentro da struct
typedef struct celula Celula;

int lista_vazia(Celula *ll);
void insere_primeiro(Celula *ll, int num);
void procura_num(Celula *ll, int proc);
void apaga_lista(Celula *ll, int apg);
void mostra_lista(Celula *ll);

int main()
{
    Celula *cel;
    int num, qtd, i;

    //alocando memoria pra celula
    cel = malloc(sizeof(Celula));
    //criando a cabeça e a cauda, declarando-as como NULL
    cel->prox = NULL;
    cel->ant = NULL;

    //confirmando que a lista esta vazia
    if(lista_vazia(cel) == 1)
    {
        printf("ERRO\n");
        return 1;
    }

    printf("Escreva o Primeiro Numero da Lista: ");
    scanf("%d", &num);

    insere_primeiro(cel, num);

    printf("Quantos mais você deseja inserir?\n");
    scanf("%d", &qtd);

    for(i = 0; i < qtd; i++)
    {
        printf("DIGITE: ");
        scanf("%d", &num);
        insere_primeiro(cel, num);
    }
    //mostrando a lista começando no primeiro registro inserido
    //pois a cabeça contem lixo
    mostra_lista(cel->prox);

    printf("DIGITE O NUMERO QUE DESEJA PROCURAR: ");
    scanf("%d", &num);

    //nunca vai começar da cabeça para nao pegar lixo na memoria, a celula já começa na primeira e nao na cabeça
    procura_num(cel->prox, num);

    printf("DIGITE UM NUMERO QUE DESEJA DELETAR: ");
    scanf("%d", &num);
    //começando após a cabeça também
    apaga_lista(cel->prox, num);

    free(cel);
    return 0;
}

int lista_vazia(Celula *ll)
{
    if(ll->prox == NULL)
    {
        return 0;
    }
    return 1;
}
void insere_primeiro(Celula *head, int num)
{
    Celula *novo;
    //criando a nova celula que sera inserida
    novo = malloc(sizeof(Celula));

    //o numero numero vai substituir o apontamento da celula anterior
    novo->prox = head->prox;

    //o novo vai estar apontando para a celula anterior
    novo->ant = head;

    //o conteudo da nova celula vai receber o valor de num
    novo->cont = num;

    //caso a celula anterior esteja apontando para algo nao NULL
    if(head->prox != NULL)
    {
        //o anterior vai apontar para o que esta atras do novo
        head->prox->ant = novo;
    }

    //a celula anterior vai apontar para a nova
    head->prox = novo;
}


void mostra_lista(Celula *ll)
{
    int i = 1;

    //enquanto a lista nao chegar em um valor nulo...
    while(ll != NULL)
    {
        //printar o conteudo da celula em questao
        printf("%d - CONTEUDO: %d\n", i, ll->cont);
        i++;
        //a celula vai receber o valor da próxima
        ll = ll->prox;
    }
}

void procura_num(Celula *ll, int proc)
{
    int i = 1;

    //enquanto a lista for diferente de nulo, vai indo para a a frente tal qual a ultima função
    while(ll != NULL)
    {
        //se o conteudo da celula for igual ao que estou procurando..
        if(ll->cont == proc)
        {
            printf("NUMERO ENCONTRADO NA POSICAO %d\n", i);
            return;
        }
        i++;
        ll = ll->prox;
    }
    printf("O NUMERO NAO EXISTE!\n");
}


void apaga_lista(Celula *ll, int apagado)
{
    int i = 1;
    Celula *cabeca;
    //a cabeça vai receber o valor da celula
    cabeca = ll;

    //celula vai receber o primeiro elemento após a cabeça
    ll = ll->prox;

    while(ll != NULL)
    {
        if(ll->cont == apagado)
        {
            //o anterior e o próximo vão receber o valor da próxima celula
            ll->ant->prox = ll->prox;
            if(ll->prox != NULL)
            {
                //se o próximo nao for nulo, o próximo e o anterior vao receber o valor do anterior
                ll->prox->ant = ll->ant;
            }
            //vai liberar a celula
            free(ll);
            printf("NUMERO APAGADO NA POSICAO %d\n", i);
            //vai mostrar a celula sem o numero apagado
            mostra_lista(cabeca);
            return;
        }
        i++;
        ll = ll->prox;
    }
}
