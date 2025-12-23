#include <stdio.h>
#include <stdlib.h>
#include "DequeEstatico.h"

struct deque
{
	int inicio, final, qtd;
	struct aluno dados [MAX];
};

/* Cria um deque estático e inicializa seus índices.
   Retorna um ponteiro para a estrutura criada ou NULL em caso de falha na alocação.
*/
Deque* cria_Deque()
{
	Deque *dq;
	dq = (Deque*) malloc(sizeof(struct deque));
	if(dq != NULL)
	{
		dq->inicio = 0;
		dq->final = 0;
		dq->qtd = 0;
	}
	return dq;
}

/* Libera a memória ocupada pelo deque.
   Recebe um ponteiro para o deque previamente criado.
*/
void libera_Deque(Deque* dq)
{
	free(dq);
}

/* Retorna a quantidade de elementos atualmente no deque.
   Retorna -1 se o ponteiro for NULL.
*/
int tamanho_Deque(Deque* dq)
{
	if(dq == NULL)
		return -1;
	return dq->qtd;
}

/* Verifica se o deque está cheio.
   Retorna 1 se cheio, 0 se não estiver e -1 se o ponteiro for NULL.
*/
int Deque_cheio(Deque* dq)
{
	if(dq == NULL)
		return -1;
	if(dq->qtd == MAX)
		return 1;
	else
		return 0;
}

/* Verifica se o deque está vazio.
   Retorna 1 se vazio, 0 se não estiver e -1 se o ponteiro for NULL.
*/
int Deque_vazio(Deque* dq)
{
	if(dq == NULL)
		return -1;
	if(dq->qtd == 0)
		return 1;
	else
		return 0;
}

/* Insere um elemento no início (frente) do deque.
   Ajusta o índice circular 'inicio' e incrementa a quantidade.
   Retorna 1 em sucesso ou 0 em falha (deque NULL ou cheio).
*/
int insereInicio_Deque(Deque* dq, struct aluno al)
{
	if(dq == NULL || dq->qtd == MAX)
		return 0;
	dq->inicio--;
	if(dq->inicio < 0)
		dq->inicio = MAX-1;
	dq->dados[dq->inicio] = al;
	dq->qtd++;
	return 1;
}

/* Insere um elemento no final (traseira) do deque.
   Atualiza o índice circular 'final' e incrementa a quantidade.
   Retorna 1 em sucesso ou 0 em falha (deque NULL ou cheio).
*/
int insereFinal_Deque(Deque* dq, struct aluno al)
{
	if(dq == NULL || dq->qtd == MAX)
		return 0;
	dq->dados[dq->final] = al;
	dq->final = (dq->final+1) %MAX;
	dq->qtd++;
	return 1;
}

/* Remove o elemento no início (frente) do deque.
   Avança o índice 'inicio' no buffer circular e decrementa a quantidade.
   Retorna 1 em sucesso ou 0 em falha (deque NULL ou vazio).
*/
int removeInicio_Deque(Deque* dq)
{
	if(dq == NULL || dq->qtd == 0)
		return 0;
	dq->inicio = (dq->inicio+1) %MAX;
	dq->qtd --;
	return 1;
}

/* Remove o elemento no final (traseira) do deque.
   Retrocede o índice 'final' no buffer circular e decrementa a quantidade.
   Retorna 1 em sucesso ou 0 em falha (deque NULL ou vazio).
*/
int removeFinal_Deque(Deque* dq)
{
	if(dq == NULL || dq->qtd == 0)
		return 0;
	dq->final--;
	if(dq->final < 0)
		dq->final = MAX-1;
	dq->qtd--;
	return 1;
}

/* Consulta (sem remover) o elemento no início do deque.
   Copia o valor para 'al'. Retorna 1 em sucesso ou 0 em falha
   (deque NULL ou vazio).
*/
int consultaInicio_Deque (Deque* dq, struct aluno *al)
{
	if(dq == NULL || dq->qtd == 0)
		return 0;
	*al = dq->dados[dq->inicio];
	return 1;
}

/* Consulta (sem remover) o elemento no final do deque.
   Copia o valor para 'al'. Retorna 1 em sucesso ou 0 em falha
   (deque NULL ou vazio).
*/
int consultaFinal_Deque(Deque* dq, struct aluno *al)
{
	if(dq == NULL || dq->qtd == 0)
		return 0;
	int pos = dq->final-1;
	if(pos < 0)
		pos = MAX-1;
	*al = dq->dados[pos];
	return 1;
}

/* Imprime todos os elementos do deque, do início ao final.
   Percorre o buffer circular começando em 'inicio' e imprime cada aluno.
*/
void imprime_Deque(Deque *dq)
{
	if (dq == NULL)
		return;
	int n, i = dq->inicio;
	for (n = 0; n < dq->qtd; n++)
	{
		printf("Matricula: %d\n", dq->dados[i].matricula);
		printf("Nome: %s\n", dq->dados[i].nome);
		printf("Notas: %f %f %f\n", dq->dados[i].n1,
			   dq->dados[i].n2,
			   dq->dados[i].n3);
		printf("-------------------------------\n");
		i = (i + 1) % MAX;
	}
}