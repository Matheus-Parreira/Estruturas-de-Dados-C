#include <stdio.h>
#include <stdlib.h>
#include "FilaEstatica.h"

struct fila
{
	int inicio, final, qtd;
	struct aluno dados [MAX];
};

/* Cria uma nova fila estática (vetor circular).
   Inicializa os índices 'inicio' e 'final' e a quantidade 'qtd'.
   Retorna ponteiro para a fila alocada ou NULL em caso de falha na alocação. */
Fila* cria_Fila()
{
Fila *fi;
	fi = (Fila*) malloc(sizeof(struct fila));
	if(fi != NULL)
	{
		fi->inicio = 0;
		fi->final = 0;
		fi->qtd = 0;
	}
	return fi;
}

/* Libera a memória ocupada pela fila.
   Parâmetros: 'fi' - ponteiro para a fila a ser liberada. */
void libera_Fila(Fila *fi)
{
	free(fi);
}

/* Retorna o número de elementos presentes na fila.
   Retorna -1 se 'fi' for NULL. */
int tamanho_Fila(Fila* fi)
{
	if (fi == NULL)
		return -1;
	return fi->qtd;
}

/* Verifica se a fila está cheia.
   Retorna 1 se cheia, 0 se não, e -1 se 'fi' for NULL. */
int Fila_cheia(Fila* fi)
{
	if (fi == NULL)
		return -1;
	if(fi->qtd == MAX)
		return 1;
	else
		return 0;
}

/* Verifica se a fila está vazia.
   Retorna 1 se vazia, 0 se contém elementos, e -1 se 'fi' for NULL. */
int Fila_vazia(Fila* fi)
{
	if (fi == NULL)
		return -1;
	if(fi->qtd == 0)
		return 1;
	else
		return 0;
}

/* Insere um elemento no final da fila (enqueue) usando buffer circular.
   Parâmetros: 'fi' - fila; 'al' - aluno a ser inserido.
   Retorna 1 em sucesso, 0 em erro (fila NULL ou cheia). */
int insere_Fila(Fila* fi, struct aluno al)
{
	if (fi == NULL)
		return 0;
	if (fi->qtd == MAX)
		return 0;
	fi->dados [fi->final] = al;
	fi->final = (fi->final+1) %MAX;
	fi->qtd++;
	return 1;
}

/* Remove o elemento do início da fila (dequeue).
   Retorna 1 em sucesso, 0 se 'fi' for NULL ou a fila estiver vazia. */
int remove_Fila(Fila* fi)
{
	if (fi == NULL || fi->qtd == 0)
		return 0;
	fi->inicio = (fi->inicio+1) %MAX;
	fi->qtd --;
	return 1;
}

/* Consulta (peek) o elemento no início da fila sem removê-lo.
   Parâmetros: 'fi' - fila; 'al' - ponteiro para receber o elemento.
   Retorna 1 em sucesso, 0 se erro ou fila vazia. */
int consulta_Fila(Fila* fi, struct aluno *al)
{
	if (fi == NULL || Fila_vazia (fi))
		return 0;
	*al = fi->dados[fi->inicio];
		return 1;
}

/* Imprime o elemento no início da fila.
   Usa os campos da estrutura 'aluno' para formatar a saída.
   Não altera a fila. */
void imprime_Fila(Fila* fi)
{
	printf("Matricula: %d\n", fi->dados[fi->inicio].matricula);
	printf("Nome: %s\n", fi->dados[fi->inicio].nome);
	printf("Notas: %.2f %.2f %.2f\n", fi->dados[fi->inicio].n1,
									  fi->dados[fi->inicio].n2,
									  fi->dados[fi->inicio].n3);
	printf("-------------------------------\n");
}