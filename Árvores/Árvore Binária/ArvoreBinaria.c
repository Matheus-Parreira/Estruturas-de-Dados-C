#include <stdio.h>
#include <stdlib.h>
#include "ArvoreBinaria.h"

struct NO
{
    int info;
    struct NO *esq;
    struct NO *dir;
};

/*
 * Cria e inicializa a árvore binária.
 * Retorna um ponteiro para a raiz (um ponteiro para ponteiro de NO).
 * Em caso de falha de alocação, retorna NULL.
 */
ArvBin* cria_ArvBin()
{
    ArvBin* raiz = (ArvBin*) malloc(sizeof(ArvBin));
    if(raiz != NULL)
        *raiz = NULL;
    return raiz;
}

/*
 * Libera recursivamente todos os nós a partir do nó fornecido.
 * Faz pós-ordem: libera subárvores esquerda e direita antes do nó.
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
 * Libera toda a estrutura da árvore: desaloca todos os nós e
 * em seguida libera o ponteiro da raiz.
 */
void libera_ArvBin(ArvBin* raiz)
{
    if(raiz == NULL)
        return;
    libera_NO(*raiz);
    free(raiz);
}

/*
 * Insere um valor na árvore binária (sem balanceamento).
 * Retorna 1 em sucesso, 0 em falha (raiz NULL, alocação falha,
 * ou valor já existe na árvore).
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
 * Verifica se a árvore está vazia.
 * Retorna 1 se vazia ou ponteiro inválido, 0 caso contrário.
 */
int estaVazia_ArvBin(ArvBin *raiz)
{
    if(raiz == NULL)
        return 1;
    if(*raiz == NULL)
        return 1;
    return 0;
}

/*
 * Calcula e retorna o número total de nós da árvore.
 * Implementado recursivamente: 1 + nós da subárvore esquerda + direita.
 */
int totalNO_ArvBin(ArvBin *raiz)
{
    if(raiz == NULL)
        return 0;
    if(*raiz == NULL)
        return 0;
    int alt_esq = totalNO_ArvBin(&((*raiz)->esq));
    int alt_dir = totalNO_ArvBin(&((*raiz)->dir));
    return(alt_esq + alt_dir + 1);
}

/*
 * Retorna a altura da árvore (número de níveis).
 * Altura de árvore vazia é 0; caso contrário 1 + max(altura_esq, altura_dir).
 */
int altura_ArvBin(ArvBin *raiz)
{
    if(raiz == NULL)
        return 0;
    if(*raiz == NULL)
        return 0;
    int alt_esq = altura_ArvBin(&((*raiz)->esq));
    int alt_dir = altura_ArvBin(&((*raiz)->dir));
    if(alt_esq > alt_dir)
        return (alt_esq + 1);
    else
        return(alt_dir + 1);
}

/*
 * Percorre a árvore em pré-ordem (raiz, esquerda, direita) e imprime os valores.
 */
void preOrdem_ArvBin(ArvBin *raiz)
{
    if(raiz == NULL)
        return;
    if(*raiz != NULL)
    {
        printf("%d\n",(*raiz)->info);
        preOrdem_ArvBin(&((*raiz)->esq));
        preOrdem_ArvBin(&((*raiz)->dir));
    }
}

/*
 * Percorre a árvore em ordem simétrica (esquerda, raiz, direita) e imprime os valores.
 * Em árvores binárias de busca, essa travessia imprime os valores ordenados.
 */
void emOrdem_ArvBin(ArvBin *raiz)
{
    if(raiz == NULL)
        return;
    if(*raiz != NULL)
    {
        emOrdem_ArvBin(&((*raiz)->esq));
        printf("%d\n",(*raiz)->info);
        emOrdem_ArvBin(&((*raiz)->dir));
    }
}

/*
 * Percorre a árvore em pós-ordem (esquerda, direita, raiz) e imprime os valores.
 * Útil para liberar nós ou processar filhos antes do pai.
 */
void posOrdem_ArvBin(ArvBin *raiz)
{
    if(raiz == NULL)
        return;
    if(*raiz != NULL)
    {
        posOrdem_ArvBin(&((*raiz)->esq));
        posOrdem_ArvBin(&((*raiz)->dir));
        printf("%d\n",(*raiz)->info);
    }
}