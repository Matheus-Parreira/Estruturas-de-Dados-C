#include <stdio.h>
#include <stdlib.h>
#include "DequeDinamico.h"

struct elemento
{
    struct elemento *ant;
    struct aluno dados;
    struct elemento *prox;
};
typedef struct elemento Elem;

struct Deque
{
    struct elemento *inicio;
    struct elemento *final;
    int qtd;
};

/* Cria um novo deque (fila de duas pontas) dinâmico.
    Retorna um ponteiro para a estrutura criada, ou NULL em caso de falha.
*/
Deque* cria_Deque()
{
    Deque* dq = (Deque*) malloc(sizeof(Deque));
    if(dq != NULL)
    {
        dq->final = NULL;
        dq->inicio = NULL;
        dq->qtd = 0;
    }
    return dq;
}

/* Libera toda a memória associada ao deque.
   Percorre e libera cada nó e, por fim, libera a estrutura 'Deque'.
*/
void libera_Deque(Deque* dq)
{
    if(dq != NULL)
    {
        Elem* no;
        while(dq->inicio != NULL)
        {
            no = dq->inicio;
            dq->inicio = dq->inicio->prox;
            free(no);
        }
        free(dq);
    }
}

/* Retorna o número de elementos presentes no deque.
   Se o ponteiro for NULL, retorna 0.
*/
int tamanho_Deque(Deque* dq)
{
    if(dq == NULL)
        return 0;
    return dq->qtd;
}

/* Verifica se o deque está vazio.
   Retorna 1 (verdadeiro) se estiver vazio ou o ponteiro for NULL, caso contrário 0.
*/
int Deque_vazio(Deque* dq)
{
    if(dq == NULL)
        return 1;
    if(dq->inicio == NULL)
        return 1;
    return 0;
}

/* Em deques dinâmicos não há condição de cheio (alocação dinâmica).
   Esta função sempre retorna 0.
*/
int Deque_cheio(Deque* dq)
{
    return 0;
}

/* Insere um elemento no final do deque.
   Retorna 1 em sucesso e 0 em caso de erro (ponteiro NULL ou falha de alocação).
*/
int insereFinal_Deque(Deque* dq, struct aluno al)
{
    if(dq == NULL)
        return 0;
    Elem *no = (Elem*) malloc(sizeof(Elem));
    if(no == NULL)
        return 0;
    no->dados = al;
    no->prox = NULL;
    if(dq->final == NULL)
    {
        no->ant = NULL;
        dq->inicio = no;
    }
    else
    {
        no->ant = dq->final;
        dq->final->prox = no;
    }
    dq->final = no;
    dq->qtd++;
    return 1;
}

/* Insere um elemento no início do deque.
   Retorna 1 em sucesso e 0 em caso de erro (ponteiro NULL ou falha de alocação).
*/
int insereInicio_Deque(Deque* dq, struct aluno al)
{
    if(dq == NULL)
        return 0;
    Elem *no = (Elem*) malloc(sizeof(Elem));
    if(no == NULL)
        return 0;
    no->dados = al;
    no->prox = dq->inicio;
    no->ant = NULL;
    if(dq->inicio == NULL)
        dq->final = no;
    else
        dq->inicio->ant = no;
    dq->inicio = no;
    dq->qtd++;
    return 1;
}


/* Remove o elemento do início do deque.
   Retorna 1 em sucesso e 0 em caso de erro (deque vazio ou ponteiro NULL).
*/
int removeInicio_Deque(Deque* dq)
{
    if(dq == NULL)
        return 0;
    if(dq->inicio == NULL)
        return 0;
    Elem *no = dq->inicio;
    dq->inicio = dq->inicio->prox;
    if(dq->inicio == NULL)
        dq->final = NULL;
    else
        dq->inicio->ant = NULL;
    free(no);
    dq->qtd--;
    return 1;
}

/* Remove o elemento do final do deque.
   Retorna 1 em sucesso e 0 em caso de erro (deque vazio ou ponteiro NULL).
*/
int removeFinal_Deque(Deque* dq)
{
    if(dq == NULL)
        return 0;
    if(dq->inicio == NULL)
        return 0;
    Elem *no = dq->final;

    if(no == dq->inicio)
    {
        dq->inicio = NULL;
        dq->final = NULL;
    }
    else
    {
        no->ant->prox = NULL;
        dq->final = no->ant;
    }
    free(no);
    dq->qtd--;
    return 1;
}

/* Consulta (lê) o elemento no início do deque sem removê-lo.
   Copia os dados para 'al' e retorna 1 em sucesso, 0 caso o deque seja NULL ou vazio.
*/
int consultaInicio_Deque(Deque* dq, struct aluno *al)
{
    if(dq == NULL)
        return 0;
    if(dq->inicio == NULL)
        return 0;
    *al = dq->inicio->dados;
    return 1;
}

/* Consulta (lê) o elemento no final do deque sem removê-lo.
   Copia os dados para 'al' e retorna 1 em sucesso, 0 caso o deque seja NULL ou vazio.
*/
int consultaFinal_Deque(Deque* dq, struct aluno *al)
{
    if(dq == NULL)
        return 0;
    if(dq->final == NULL)
        return 0;
    *al = dq->final->dados;
    return 1;
}

/* Imprime todos os elementos do deque, do início ao fim,
   mostrando matrícula, nome e as três notas de cada aluno.
*/
void imprime_Deque(Deque* dq)
{
    if(dq == NULL)
        return;
    Elem* no = dq->inicio;
    while(no != NULL)
    {
        printf("Matricula: %d\n",no->dados.matricula);
        printf("Nome: %s\n",no->dados.nome);
        printf("Notas: %f %f %f\n",no->dados.n1,
                                   no->dados.n2,
                                   no->dados.n3);
        printf("-------------------------------\n");
        no = no->prox;
    }
}