#include <stdio.h>
#include <stdlib.h>
#include "ListaDinEncadCirc.h"

typedef struct elemento
{
	struct aluno dados;
	struct elemento *prox;
}Elem;

/*
 * cria_lista
 * Aloca e inicializa uma lista circular dinâmica vazia.
 * Retorno: ponteiro para a lista criada (NULL em caso de falha de alocação).
 */
Lista* cria_lista() // Cria a lista;
{
	Lista *li = (Lista*) malloc(sizeof(Lista));
	if(li != NULL)
		*li = NULL;
	return li;
}

/*
 * libera_lista
 * Libera todos os nós da lista e a estrutura de controle da lista.
 * Parâmetro: 'li' - ponteiro para a lista a ser liberada.
 */
void libera_lista(Lista* li)
{
	if(li != NULL && (*li) != NULL)
	{
		Elem *aux, *no = *li;
		
		while((*li) != no->prox)
		{ 
			aux = no;
			no = no->prox;
			free(aux);
		}		
		free(no);
		free(li);
	}
}

/*
 * tamanho_lista
 * Retorna o número de elementos presentes na lista.
 * Parâmetro: 'li' - ponteiro para a lista.
 * Retorno: quantidade de elementos (0 se lista inválida ou vazia).
 */
int tamanho_lista(Lista* li)
{
	if(li == NULL || (*li) == NULL)
		return 0;
	int cont = 0;
	Elem* no = *li;
	do
	{
		cont++;
		no = no->prox;
	}
	while(no != (*li));
	return cont;
}

/*
 * lista_cheia
 * Em listas dinâmicas normalmente não existe o conceito de "cheia".
 * Aqui a função sempre retorna 0 (falsa), indicando que nunca está cheia.
 */
int lista_cheia(Lista* li)
{
	return 0;
}

/*
 * lista_vazia
 * Verifica se a lista está vazia.
 * Parâmetro: 'li' - ponteiro para a lista.
 * Retorno: 1 se vazia ou inválida, 0 caso contrário.
 */
int lista_vazia(Lista *li)
{
	if(li == NULL || *li == NULL)
		return 1;        
	return 0;
}

/*
 * insere_lista_inicio
 * Insere um novo elemento no início da lista circular.
 * Parâmetros: 'li' - ponteiro para a lista; 'al' - dados do aluno a inserir.
 * Retorno: 1 em sucesso, 0 em falha (lista inválida ou sem memória).
 */
int insere_lista_inicio(Lista* li, struct aluno al)
{
	if(li == NULL)
		return 0;
	Elem *no = (Elem*) malloc(sizeof(Elem));
	if(no == NULL)
		return 0;	
	no->dados = al;
	if((*li) == NULL)
	{
		*li = no;
		no->prox = no;
	}
	else
	{
		Elem *aux = *li;
		while(aux->prox != (*li))
		{
			aux = aux->prox;
		}
		aux->prox = no;
		no->prox = *li;
		*li = no;
	}
	return 1;
}

/*
 * insere_lista_final
 * Insere um novo elemento ao final da lista circular.
 * Parâmetros: 'li' - ponteiro para a lista; 'al' - dados do aluno a inserir.
 * Retorno: 1 em sucesso, 0 em falha.
 */
int insere_lista_final(Lista* li, struct aluno al)
{
	if(li == NULL)
		return 0;	
	Elem *no = (Elem*) malloc(sizeof(Elem));
	if(no == NULL)
		return 0;
	no->dados = al;
	if((*li) == NULL)
	{
		*li = no;
		no->prox = no;
	}
	else
	{
		Elem *aux = *li;
		while(aux->prox != (*li))
		{
			aux = aux->prox;
		}	
		aux->prox = no;
		no->prox = *li;
	}
	return 1;
}

/*
 * insere_lista_ordenada
 * Insere um novo elemento mantendo a ordenação por 'matricula'.
 * Parâmetros: 'li' - ponteiro para a lista; 'al' - dados do aluno a inserir.
 * Retorno: 1 em sucesso, 0 em falha.
 */
int insere_lista_ordenada(Lista* li, struct aluno al)
{
	if(li == NULL)
		return 0;	
	Elem *no = (Elem*) malloc(sizeof(Elem));
	if(no == NULL)
		return 0;	
	no->dados = al;
	if((*li) == NULL)
	{
		*li = no;
		no->prox = no;
		return 1;
	}
	else
	{
		if((*li)->dados.matricula > al.matricula)
		{ 
			Elem *atual = *li;
			while(atual->prox != (*li)) 
				atual = atual->prox; 
			no->prox = *li;
			atual->prox = no;
			*li = no;
			return 1;
		}		
		Elem *ant = *li, *atual = (*li)->prox;
		while(atual != (*li) && atual->dados.matricula < al.matricula)
		{
			ant = atual;
			atual = atual->prox;
		}
		ant->prox = no;
		no->prox = atual;
		return 1;
	}		
}

/*
 * remove_lista_inicio
 * Remove o elemento que está no início da lista circular.
 * Parâmetro: 'li' - ponteiro para a lista.
 * Retorno: 1 em sucesso, 0 em falha (lista inválida ou vazia).
 */
int remove_lista_inicio(Lista* li)
{        
	if(li == NULL || (*li) == NULL)
		return 0;
	if((*li) == (*li)->prox)
	{
		free(*li);
		*li = NULL;
		return 1;
	}	
	Elem *atual = *li;
	while(atual->prox != (*li))
		atual = atual->prox;	
	Elem *no = *li;
	atual->prox = no->prox;
	*li = no->prox;
	free(no);
	return 1;
}

/*
 * remove_lista_final
 * Remove o elemento que está no final da lista circular.
 * Parâmetro: 'li' - ponteiro para a lista.
 * Retorno: 1 em sucesso, 0 em falha.
 */
int remove_lista_final(Lista* li)
{
	if(li == NULL || (*li) == NULL)
		return 0;	
	if((*li) == (*li)->prox)
	{
		free(*li);
		*li = NULL;
		return 1;
	}
	Elem *ant, *no = *li;
	while(no->prox != (*li))
	{
		ant = no;
		no = no->prox;
	} 	
	ant->prox = no->prox;
	free(no);	
	return 1;
}

/*
 * remove_lista
 * Remove o primeiro elemento com matrícula igual a 'mat'.
 * Parâmetros: 'li' - ponteiro para a lista; 'mat' - matrícula a ser removida.
 * Retorno: 1 em sucesso, 0 se não encontrou ou falha.
 */
int remove_lista(Lista* li, int mat)
{
	if(li == NULL || (*li) == NULL)
		return 0;		
	Elem *no = *li;
	if(no->dados.matricula == mat)
	{
		if(no == no->prox)
		{
			free(no);
			*li = NULL;
			return 1;
		}
		else
		{
			Elem *ult = *li;
			while(ult->prox != (*li))
				ult = ult->prox;
			ult->prox = (*li)->prox;
			*li = (*li)->prox;
			free(no);
			return 1; 
		}
	}	
	Elem *ant = no;
	no = no->prox;
	while(no != (*li) && no->dados.matricula != mat)
	{
		ant = no;
		no = no->prox;
	}
	if(no == *li)
		return 0;	
	ant->prox = no->prox;
	free(no);
	return 1;
}

/*
 * busca_lista_pos
 * Busca o elemento na posição 'pos' e copia seus dados para 'al'.
 * Parâmetros: 'li' - ponteiro para a lista; 'pos' - posição desejada; 'al' - saída dos dados.
 * Retorno: 1 em sucesso, 0 se posição inválida ou lista vazia.
 */
int busca_lista_pos(Lista *li, int pos, struct aluno *al)
{
	if(li == NULL || (*li) == NULL || pos <= 0)
		return 0;	
	Elem *no = *li;
	int i = 1;
	while(no->prox != (*li) && i < pos)
	{
		no = no->prox;
		i++;
	}
	if(i != pos)
		return 0;
	else
	{
		*al = no->dados;
		return 1;
	}
}

/*
 * busca_lista_mat
 * Procura um elemento pela matrícula 'mat' e copia seus dados para 'al'.
 * Parâmetros: 'li' - ponteiro para a lista; 'mat' - matrícula a buscar; 'al' - saída dos dados.
 * Retorno: 1 em sucesso, 0 se não encontrado ou lista inválida.
 */
int busca_lista_mat(Lista *li, int mat, struct aluno *al)
{
	if(li == NULL || (*li) == NULL)
		return 0;	
	Elem *no = *li;
	while(no->prox != (*li) && no->dados.matricula != mat) 
		no = no->prox;
	if(no->dados.matricula != mat)
		return 0;
	else
	{
		*al = no->dados;
		return 1;
	}
}

/*
 * imprime_lista
 * Imprime os dados de todos os elementos da lista no formato legível.
 * Parâmetro: 'li' - ponteiro para a lista.
 */
void imprime_lista(Lista *li)
{
	if(li == NULL || (*li) == NULL)
		return;
	Elem *no = *li;
	do
	{
		printf("Matricula: %d\n",no->dados.matricula);
        printf("Nome: %s\n",no->dados.nome);
        printf("Notas: %.1f %.1f %.1f\n",no->dados.n1,
                                   no->dados.n2,
                                   no->dados.n3);
        printf("-------------------------------\n");
        no = no->prox;
	}
	while(no != (*li));
}