#include <stdio.h>
#include <stdlib.h>
#include "ListaDinDupEncad.h"

struct elemento
{
	struct elemento *ant;
    struct aluno dados;
    struct elemento *prox;
};

typedef struct elemento Elem;

/*
 * cria_lista
 * Aloca e inicializa uma lista dinâmica duplamente encadeada.
 * Retorna um ponteiro para a lista (tipo 'Lista*'), ou NULL em caso de erro.
 */
Lista *cria_lista()
{
    Lista *li = (Lista*) malloc(sizeof(Lista));
    if(li != NULL)
        *li = NULL;
    return li;
}

/*
 * libera_lista
 * Percorre a lista liberando todos os nós e, por fim, libera o ponteiro da lista.
 * Recebe Lista *li e não retorna valor.
 */
void libera_lista(Lista *li)
{
	if(li != NULL)
	{ 
        Elem *no;
        while((*li) != NULL)
		{
            no = *li;
            *li = (*li)->prox;
            free(no);
        }
        free(li);
    }
}

/*
 * consulta_lista_pos
 * Busca o elemento na posição 'pos' e, se encontrado,
 * copia os dados para 'al' retornando 1. Retorna 0 caso contrário.
 */
int consulta_lista_pos(Lista* li, int pos, struct aluno *al)
{
    if(li == NULL || pos <= 0)
        return 0;
	Elem *no = *li;
    int i = 1;
    while(no != NULL && i < pos)
	{
        no = no->prox;
        i++;
    }   
	if(no == NULL)
        return 0;
    else
	{
        *al = no->dados;
        return 1;
    }
}

/*
 * consulta_lista_mat
 * Procura um elemento pela matrícula 'mat' e copia os dados para 'al' se encontrado.
 * Retorna 1 em sucesso e 0 se não encontrado em caso de erro.
 */
int consulta_lista_mat(Lista *li, int mat, struct aluno *al)
{
    if(li == NULL)
        return 0;
	Elem *no = *li;
    while(no != NULL && no->dados.matricula != mat)
	{
        no = no->prox;
    }
	if(no == NULL)
        return 0;
    else
	{ 
        *al = no->dados;
        return 1;
    }
}

/*
 * insere_lista_final
 * Insere um novo nó contendo 'al' ao final da lista.
 * Retorna 1 em sucesso e 0 em caso de erro (lista inválida ou falha de alocação).
 */
int insere_lista_final(Lista *li, struct aluno al)
{
    if(li == NULL)
        return 0;
	Elem *no;
    no = (Elem*) malloc(sizeof(Elem));
    if(no == NULL)
        return 0;
	no->dados = al;
    no->prox = NULL;
	if((*li) == NULL)
	{
		no->ant = NULL;
        *li = no;
    }
	else
	{
        Elem *aux;
        aux = *li;
        while(aux->prox != NULL)
		{
            aux = aux->prox;
        }
        aux->prox = no;
        no->ant = aux;
    }
    return 1;
}

/*
 * insere_lista_inicio
 * Insere um novo nó contendo 'al' no início da lista.
 * Atualiza os ponteiros 'ant'/'prox' conforme necessário.
 */
int insere_lista_inicio(Lista *li, struct aluno al)
{
    if(li == NULL)
        return 0;
	Elem *no;
    no = (Elem*) malloc(sizeof(Elem));
    if(no == NULL)
        return 0;
	no->dados = al;
    no->prox = (*li);
    no->ant = NULL;
	if(*li != NULL)
		(*li)->ant = no;
	*li = no;
    return 1;
}

/*
 * insere_lista_ordenada
 * Insere 'al' em ordem crescente pela matrícula.
 * Mantém a lista ordenada e ajusta os ponteiros 'ant' e 'prox'.
 */
int insere_lista_ordenada(Lista *li, struct aluno al)
{
    if(li == NULL)
        return 0;
	Elem *no = (Elem*) malloc(sizeof(Elem));
    if(no == NULL)
        return 0;
    no->dados = al;
	if((*li) == NULL)
	{
        no->prox = NULL;
        no->ant = NULL;
		*li = no;
        return 1;
    }
    else
	{ 
        Elem *ante, *atual = *li;
        while(atual != NULL && atual->dados.matricula < al.matricula)
		{
            ante = atual;
            atual = atual->prox;
        }
		if(atual == *li)
		{
            no->ant = NULL;
            (*li)->ant = no;
			no->prox = (*li);
            *li = no;
        }
		else
		{
			no->prox = ante->prox;
			no->ant = ante;
			ante->prox = no;
			if(atual != NULL)
				atual->ant = no;
        }
        return 1;
    }
}

/*
 * remove_lista
 * Remove o primeiro nó cuja matrícula é 'mat'.
 * Retorna 1 se removido com sucesso, 0 se não encontrado ou em caso de erro.
 */
int remove_lista(Lista *li, int mat)
{
    if(li == NULL || (*li) == NULL)
        return 0;
    Elem *no = *li;
    while(no != NULL && no->dados.matricula != mat)
        no = no->prox;
	if(no == NULL)
        return 0;
    
	if(no->ant == NULL)
        *li = no->prox;
    else
    	no->ant->prox = no->prox;
    
	if(no->prox != NULL)
    	no->prox->ant = no->ant; 
	free(no);
    return 1;
}

/*
 * remove_lista_inicio
 * Remove o primeiro nó da lista (se existir) e ajusta os ponteiros.
 * Retorna 1 em sucesso e 0 em caso de lista vazia/erro.
 */
int remove_lista_inicio(Lista *li)
{
    if(li == NULL || (*li) == NULL)
        return 0;
    Elem *no = *li;
    *li = no->prox;
    if(no->prox != NULL)
    	no->prox->ant = NULL;
	free(no);
    return 1;
}

/*
 * remove_lista_final
 * Remove o último nó da lista (se existir) e ajusta os ponteiros.
 * Retorna 1 em sucesso e 0 se a lista for inválida ou vazia.
 */
int remove_lista_final(Lista *li)
{
    if(li == NULL || (*li) == NULL)
        return 0;
    Elem *no = *li;
    while(no->prox != NULL)
        no = no->prox;
    if(no->ant == NULL)
        *li = no->prox;
    else
        no->ant->prox = NULL;
    free(no);
    return 1;
}

/*
 * tamanho_lista
 * Retorna o número de elementos atualmente presentes na lista.
 */
int tamanho_lista(Lista *li)
{
    if(li == NULL)
        return 0;
	int cont = 0;
    Elem* no = *li;
	while(no != NULL)
	{
        cont++;
        no = no->prox;
    }
    return cont;
}

/*
 * lista_cheia
 * Para listas dinâmicas a função retorna sempre 0 (não há limite fixo).
 */
int lista_cheia(Lista *li)
{
    return 0;
}

/*
 * lista_vazia
 * Retorna 1 se a lista estiver vazia ou inválida, caso contrário 0.
 */
int lista_vazia(Lista *li)
{
    if(li == NULL || *li == NULL)
        return 1;
    return 0;
}

/*
 * imprime_lista
 * Percorre a lista imprimindo os campos de cada 'struct aluno'.
 */
void imprime_lista(Lista *li)
{
    if(li == NULL)
        return;
    Elem* no = *li;
	while(no != NULL)
	{
        printf("Matricula: %d\n",no->dados.matricula);
        printf("Nome: %s\n",no->dados.nome);
        printf("Notas: %.2f %.2f %.2f\n",no->dados.n1,
                                   no->dados.n2,
                                   no->dados.n3);
        printf("-------------------------------\n");
    	no = no->prox;
    }
}