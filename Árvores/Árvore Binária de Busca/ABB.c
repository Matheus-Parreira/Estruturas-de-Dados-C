#include <stdio.h>
#include <stdlib.h>
#include "ABB.h"

struct NO
{
    int info;
    struct NO* esq;
    struct NO* dir;
};

/*
 * cria_ArvBin
 * Cria e inicializa uma árvore binária de busca (ponteiro para a raiz).
 * Retorno: ponteiro para a raiz alocada (tipo ArvBin*). Se não houver
 * memória disponível, retorna NULL.
 */
ArvBin* cria_ArvBin()
{
    ArvBin* raiz = (ArvBin*) malloc(sizeof(ArvBin));

    if(raiz != NULL)
        *raiz = NULL;  

    return raiz;
}

/*
 * libera_NO
 * Libera recursivamente os nós da subárvore apontada por 'no'.
 * Parâmetros: 'no' - ponteiro para o nó raiz da subárvore a ser liberada.
 * Observação: a função libera os nós em pós-ordem para evitar vazamentos.
 */
void libera_NO(struct NO* no)
{
    if(no == NULL)
        return;
    
    libera_NO(no->esq);
    libera_NO(no->dir);
    free(no);
    no = NULL;
}

/*
 * libera_ArvBin
 * Libera toda a árvore e o ponteiro para a raiz.
 * Parâmetros: 'raiz' - ponteiro para o ponteiro da raiz (ArvBin*).
 */
void libera_ArvBin(ArvBin* raiz)
{
    if(raiz == NULL)
        return;

    libera_NO(*raiz);
    free(raiz);
}

/*
 * insere_ArvBin
 * Insere um novo valor na árvore binária de busca mantendo a propriedade
 * de ordenação (valores menores à esquerda, maiores à direita).
 * Parâmetros: 'raiz' - ponteiro para o ponteiro da raiz. 'valor' - inteiro a inserir.
 * Retorno: 1 em caso de sucesso, 0 em caso de erro (árvore inválida ou valor já existe).
 */
int insere_ArvBin(ArvBin* raiz, int valor)
{
    if(raiz == NULL)
        return 0;

    struct NO* novo;
    novo = (struct NO*) malloc(sizeof(struct NO));
    if(novo == NULL)
        return 0;

    novo->info = valor;
    novo->dir = NULL;
    novo->esq = NULL;

    if(*raiz == NULL)
        *raiz = novo;
    else
    {
        struct NO* atual = *raiz;
        struct NO* ant = NULL;
        while(atual != NULL)
        {
            ant = atual;
            if(valor == atual->info)
            {
                free(novo);
                return 0;
            }
            if(valor > atual->info)
                atual = atual->dir;
            else
                atual = atual->esq;
        }
        if(valor > ant->info)
            ant->dir = novo;
        else
            ant->esq = novo;
    }
    return 1;
}

/*
 * remove_atual
 * Remove o nó apontado por 'atual' e reencadeia a subárvore retornando
 * o novo ponteiro que deve substituir 'atual' no pai.
 * Parâmetros: 'atual' - ponteiro para o nó a ser removido.
 * Retorno: ponteiro para o nó que substitui o removido (pode ser NULL).
 */
struct NO* remove_atual(struct NO* atual)
{
    struct NO *no1, *no2;
    if(atual->esq == NULL)
    {
        no2 = atual->dir;
        free(atual);
        return no2;
    }

    no1 = atual;
    no2 = atual->esq;
    while(no2->dir != NULL)
    {
        no1 = no2;
        no2 = no2->dir;
    }

    if(no1 != atual)
    {
        no1->dir = no2->esq;
        no2->dir = atual->esq;
    }
    no2->dir = atual->dir;

    free(atual);
    return no2;
}

/*
 * remove_ArvBin
 * Remove o nó que contém 'valor' da árvore, preservando a estrutura da ABB.
 * Parâmetros: 'raiz' - ponteiro para o ponteiro da raiz. 'valor' - inteiro a remover.
 * Retorno: 1 se o valor foi removido com sucesso, 0 se não foi encontrado.
 */
int remove_ArvBin(ArvBin* raiz, int valor)
{
    if(*raiz == NULL)
        return 0;

    struct NO* ant = NULL;
    struct NO* atual = *raiz;
    while(atual != NULL)
    {
        if(valor == atual->info)
        {
            if(atual == *raiz)
                *raiz = remove_atual(atual);
            else
            {
                if (ant->dir == atual)
                    ant->dir = remove_atual(atual);
                else
                    ant->esq = remove_atual(atual);
            }
            return 1;
        }
        ant = atual;
        if (valor > atual->info)
            atual = atual->dir;
        else
            atual = atual->esq;
    }
    return 0;
}

/*
 * estaVazia_ArvBin
 * Verifica se a árvore está vazia.
 * Parâmetros: 'raiz' - ponteiro para o ponteiro da raiz.
 * Retorno: 1 se vazia ou inválida, 0 caso contrário.
 */
int estaVazia_ArvBin(ArvBin* raiz)
{
    if(raiz == NULL)
        return 1;
    if(*raiz == NULL)
        return 1;
    return 0;
}

/*
 * totalNO_ArvBin
 * Calcula o número total de nós na árvore.
 * Parâmetros: 'raiz' - ponteiro para o ponteiro da raiz.
 * Retorno: número inteiro de nós (0 se árvore inválida ou vazia).
 */
int totalNO_ArvBin(ArvBin* raiz)
{
    if(raiz == NULL)
        return 0;
    if(*raiz == NULL)
        return 0;
    int alt_esq = totalNO_ArvBin(&((*raiz)->esq));
    int alt_dir = totalNO_ArvBin(&((*raiz)->dir));
    return (alt_esq + alt_dir + 1);
}

/*
 * altura_ArvBin
 * Calcula a altura (profundidade máxima) da árvore.
 * Parâmetros: 'raiz' - ponteiro para o ponteiro da raiz.
 * Retorno: altura da árvore (0 para árvore vazia ou inválida).
 */
int altura_ArvBin(ArvBin* raiz)
{
    if(raiz == NULL)
        return 0;
    if(*raiz == NULL)
        return 0;
    
    int alt_esq = altura_ArvBin(&((*raiz)->esq));
    int alt_dir = altura_ArvBin(&((*raiz)->dir));
    if(alt_esq > alt_dir)
        return(alt_esq + 1);
    else
        return (alt_dir + 1);
}

/*
 * consulta_ArvBin
 * Procura por 'valor' na árvore binária de busca.
 * Parâmetros: 'raiz' - ponteiro para o ponteiro da raiz. 'valor' - inteiro a buscar.
 * Retorno: 1 se encontrado, 0 caso contrário.
 */
int consulta_ArvBin(ArvBin* raiz, int valor)
{
    if(raiz == NULL)
        return 0;

    struct NO* atual = *raiz;
    while(atual != NULL)
    {
        if(valor == atual->info)
            return 1;
        if(valor > atual->info)
            atual = atual->dir;
        else
            atual = atual->esq;
    }
    return 0;
}

/*
 * preOrdem_ArvBin
 * Percorre a árvore em pré-ordem (raiz, esquerda, direita) e imprime os valores.
 * Parâmetros: 'raiz' - ponteiro para o ponteiro da raiz.
 */
void preOrdem_ArvBin(ArvBin* raiz)
{
    if(raiz == NULL)
        return;
    if(*raiz != NULL)
    {
        printf("%d\n", (*raiz)->info);
        preOrdem_ArvBin(&((*raiz)->esq));
        preOrdem_ArvBin(&((*raiz)->dir));
    }
}

/*
 * emOrdem_ArvBin
 * Percorre a árvore em ordem (esquerda, raiz, direita) e imprime os valores.
 * Em uma ABB, este percurso imprime os elementos em ordem crescente.
 * Parâmetros: 'raiz' - ponteiro para o ponteiro da raiz.
 */
void emOrdem_ArvBin(ArvBin* raiz)
{
    if(raiz == NULL)
        return;
    if(*raiz != NULL)
    {
        emOrdem_ArvBin(&((*raiz)->esq));
        printf("%d\n", (*raiz)->info);
        emOrdem_ArvBin(&((*raiz)->dir));
    }
}

/*
 * posOrdem_ArvBin
 * Percorre a árvore em pós-ordem (esquerda, direita, raiz) e imprime os valores.
 * Parâmetros: 'raiz' - ponteiro para o ponteiro da raiz.
 */
void posOrdem_ArvBin(ArvBin* raiz)
{
    if(raiz == NULL)
        return;
    if(*raiz != NULL)
    {
        posOrdem_ArvBin(&((*raiz)->esq));
        posOrdem_ArvBin(&((*raiz)->dir));
        printf("%d\n", (*raiz)->info);
    }
}