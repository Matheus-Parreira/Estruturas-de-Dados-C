#include <stdio.h>
#include <stdlib.h>
#include "ArvoreAVL.h"

struct NO
{
    int info;
    int altura;
    struct NO* esq;
    struct NO* dir;
};

/*
 * cria_ArvAVL
 * Aloca e inicializa a raiz da árvore AVL.
 * Retorna um ponteiro para a raiz (tipo ArvAVL*), ou NULL em caso de erro.
 */
ArvAVL* cria_ArvAVL()
{
    ArvAVL* raiz = (ArvAVL*)malloc(sizeof(ArvAVL));
    if(raiz != NULL)
       *raiz = NULL;
    return raiz;
}

/*
 * libera_NO
 * Libera recursivamente todos os nós a partir do nó informado.
 * Usada internamente para desalocar subárvores.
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
 * libera_ArvAVL
 * Desaloca toda a árvore AVL: libera os nós e a própria estrutura da raiz.
 */
void libera_ArvAVL(ArvAVL* raiz)
{
    if(raiz == NULL)
        return;

    libera_NO(*raiz);
    free(raiz);
}

/*
 * altura_NO
 * Retorna a altura armazenada no nó; convenção: nó NULL -> -1.
 */
int altura_NO(struct NO* no)
{
    if(no == NULL)
        return -1;
    else
        return no->altura;
}

/*
 * fatorBalanceamento_NO
 * Calcula o fator de balanceamento do nó como |altura(esq) - altura(dir)|.
 */
int fatorBalanceamento_NO(struct NO* no)
{
    return labs(altura_NO(no->esq) - altura_NO(no->dir));
}

/*
 * maior
 * Retorna o maior entre dois inteiros (utilitário auxiliar).
 */
int maior(int x, int y)
{
    if(x > y)
        return x;
    else
        return y;
}

/*
 * estaVazia_ArvAVL
 * Retorna 1 se a árvore estiver vazia ou se a raiz for NULL; caso contrário 0.
 */
int estaVazia_ArvAVL(ArvAVL* raiz)
{
    if(raiz == NULL)
        return 1;

    if(*raiz == NULL)
        return 1;

    return 0;
}

/*
 * totalNO_ArvAVL
 * Conta recursivamente o número total de nós na árvore.
 */
int totalNO_ArvAVL(ArvAVL* raiz)
{
    if(raiz == NULL)
        return 0;

    if(*raiz == NULL)
        return 0;

    int alt_esq = totalNO_ArvAVL(&((*raiz)->esq));
    int alt_dir = totalNO_ArvAVL(&((*raiz)->dir));
    return (alt_esq + alt_dir + 1);
}

/*
 * altura_ArvAVL
 * Calcula a altura da árvore (número de níveis) de forma recursiva.
 */
int altura_ArvAVL(ArvAVL* raiz)
{
    if(raiz == NULL)
        return 0;

    if(*raiz == NULL)
        return 0;

    int alt_esq = altura_ArvAVL(&((*raiz)->esq));
    int alt_dir = altura_ArvAVL(&((*raiz)->dir));

    if(alt_esq > alt_dir)
        return (alt_esq + 1);
    else
        return (alt_dir + 1);
}

/*
 * preOrdem_ArvAVL
 * Percorre a árvore em pré-ordem (raiz, esquerda, direita) e imprime cada nó.
 */
void preOrdem_ArvAVL(ArvAVL* raiz)
{
    if(raiz == NULL)
        return;
    if(*raiz != NULL)
    {
        printf("No %d: H(%d)\n", (*raiz)->info, altura_NO(*raiz));
        preOrdem_ArvAVL(&((*raiz)->esq));
        preOrdem_ArvAVL(&((*raiz)->dir));
    }
}

/*
 * emOrdem_ArvAVL
 * Percorre a árvore em ordem (esquerda, raiz, direita) e imprime cada nó e seu fator de balanceamento.
 */
void emOrdem_ArvAVL(ArvAVL* raiz)
{
    if(raiz == NULL)
        return;
    if(*raiz != NULL)
    {
        emOrdem_ArvAVL(&((*raiz)->esq));
        printf("No %d: H(%d) fb(%ld)\n", (*raiz)->info, altura_NO(*raiz), (long int)altura_NO((*raiz)->esq) - altura_NO((*raiz)->dir));
        emOrdem_ArvAVL(&((*raiz)->dir));
    }
}

/*
 * posOrdem_ArvAVL
 * Percorre a árvore em pós-ordem (esquerda, direita, raiz) e imprime cada nó.
 */
void posOrdem_ArvAVL(ArvAVL* raiz)
{
    if(raiz == NULL)
        return;
    if(*raiz != NULL)
    {
        posOrdem_ArvAVL(&((*raiz)->esq));
        posOrdem_ArvAVL(&((*raiz)->dir));
        printf("%d\n", (*raiz)->info);
    }
}

/*
 * consulta_ArvAVL
 * Busca um valor na árvore; retorna 1 se encontrado, 0 caso contrário.
 */
int consulta_ArvAVL(ArvAVL* raiz, int valor)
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
 * RotacaoLL
 * Executa rotação à direita (LL) para corrigir desbalanceamento na subárvore esquerda.
 */
void RotacaoLL(ArvAVL* A)
{                          
    printf("RotacaoLL\n");
    struct NO* B;
    B = (*A)->esq;
    (*A)->esq = B->dir;
    B->dir =* A;

    (*A)->altura = maior(altura_NO((*A)->esq), altura_NO((*A)->dir)) + 1;
    B->altura = maior(altura_NO(B->esq), (*A)->altura) + 1;

   *A = B;
}

/*
 * RotacaoRR
 * Executa rotação à esquerda (RR) para corrigir desbalanceamento na subárvore direita.
 */
void RotacaoRR(ArvAVL* A)
{                          
    printf("RotacaoRR\n");
    struct NO* B;
    B = (*A)->dir;
    (*A)->dir = B->esq;
    B->esq = (*A);

    (*A)->altura = maior(altura_NO((*A)->esq), altura_NO((*A)->dir)) + 1;
    B->altura = maior(altura_NO(B->dir), (*A)->altura) + 1;

    (*A) = B;
}

/*
 * RotacaoLR
 * Executa rotação dupla (LR): primeiro RR na subárvore esquerda, depois LL.
 */
void RotacaoLR(ArvAVL* A)
{ 
    RotacaoRR(&(*A)->esq);
    RotacaoLL(A);
}

/*
 * RotacaoRL
 * Executa rotação dupla (RL): primeiro LL na subárvore direita, depois RR.
 */
void RotacaoRL(ArvAVL* A)
{ 
    RotacaoLL(&(*A)->dir);
    RotacaoRR(A);
}

/*
 * insere_ArvAVL
 * Insere um valor na árvore AVL mantendo o balanceamento. Retorna 1 em sucesso, 0 em falha.
 * Realiza rotações quando necessário para manter as propriedades AVL.
 */
int insere_ArvAVL(ArvAVL* raiz, int valor)
{
    int res;

    if(*raiz == NULL)
    {
        struct NO* novo;
        novo = (struct NO*)malloc(sizeof(struct NO));
        if(novo == NULL)
            return 0;

        novo->info = valor;
        novo->altura = 0;
        novo->esq = NULL;
        novo->dir = NULL;
        *raiz = novo;
        return 1;
    }

    struct NO* atual = *raiz;

    if(valor < atual->info)
    {
        if((res = insere_ArvAVL(&(atual->esq), valor)) == 1)
        {
            if(fatorBalanceamento_NO(atual) >= 2)
            {
                if(valor < (*raiz)->esq->info)
                    RotacaoLL(raiz);
                else
                    RotacaoLR(raiz);
            }
        }
    }
    else
    {
        if(valor > atual->info)
        {
            if((res = insere_ArvAVL(&(atual->dir), valor)) == 1)
            {
                if(fatorBalanceamento_NO(atual) >= 2)
                {
                    if((*raiz)->dir->info < valor)
                        RotacaoRR(raiz);
                    else
                        RotacaoRL(raiz);
                }
            }
        }
        else
        {
            printf("Valor duplicado!!\n");
            return 0;
        }
    }
    atual->altura = maior(altura_NO(atual->esq), altura_NO(atual->dir)) + 1;
    return res;
}

/*
 * procuraMenor
 * Retorna o nó com o menor valor na subárvore dada (usado para remoção).
 */
struct NO* procuraMenor(struct NO* atual)
{
    struct NO* no1 = atual;
    struct NO* no2 = atual->esq;
    while(no2 != NULL)
    {
        no1 = no2;
        no2 = no2->esq;
    }
    return no1;
}

/*
 * remove_ArvAVL
 * Remove um valor da árvore AVL mantendo o balanceamento. Retorna 1 em sucesso, 0 se não existir.
 * Trata os casos de nó folha, nó com um filho e nó com dois filhos (substituído pelo sucessor).
 */
int remove_ArvAVL(ArvAVL* raiz, int valor)
{
    if(*raiz == NULL)
    {
        printf("valor não existe!!\n");
        return 0; 
    }

    int res;
    if(valor < (*raiz)->info)
    {
        if((res = remove_ArvAVL(&(*raiz)->esq, valor)) == 1)
        {
            if(fatorBalanceamento_NO(*raiz) >= 2)
            {
                if(altura_NO((*raiz)->dir->esq) <= altura_NO((*raiz)->dir->dir))
                    RotacaoRR(raiz);
                else
                    RotacaoRL(raiz);
            }
        }
    }
    else if((*raiz)->info < valor)
    {
        if((res = remove_ArvAVL(&(*raiz)->dir, valor)) == 1)
        {
            if(fatorBalanceamento_NO(*raiz) >= 2)
            {
                if(altura_NO((*raiz)->esq->dir) <= altura_NO((*raiz)->esq->esq))
                    RotacaoLL(raiz);
                else
                    RotacaoLR(raiz);
            }
        }
    }
    else
    {
        if(((*raiz)->esq == NULL || (*raiz)->dir == NULL))
        {
            struct NO* oldNode = (*raiz);
            if((*raiz)->esq != NULL)
               *raiz = (*raiz)->esq;
            else
               *raiz = (*raiz)->dir;
            free(oldNode);
        }
        else
        {
            struct NO* temp = procuraMenor((*raiz)->dir);
            (*raiz)->info = temp->info;
            remove_ArvAVL(&(*raiz)->dir, (*raiz)->info);

            if(fatorBalanceamento_NO(*raiz) >= 2)
            {
                if(altura_NO((*raiz)->esq->dir) <= altura_NO((*raiz)->esq->esq))
                    RotacaoLL(raiz);
                else
                    RotacaoLR(raiz);
            }
        }
        if(*raiz != NULL)
            (*raiz)->altura = maior(altura_NO((*raiz)->esq), altura_NO((*raiz)->dir)) + 1;
        return 1;
    }
    (*raiz)->altura = maior(altura_NO((*raiz)->esq), altura_NO((*raiz)->dir)) + 1;
    
    return res;
}