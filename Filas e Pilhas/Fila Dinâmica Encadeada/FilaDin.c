#include <stdio.h>
#include <stdlib.h>
#include "FilaDin.h"

struct elemento
{
	struct aluno dados;
	struct elemento *prox;
};
typedef struct elemento Elem;

struct fila
{
	struct elemento *inicio;
	struct elemento *final;
	int qtd;
};

/*
 * cria_Fila
 * Cria e inicializa uma nova fila dinâmica.
 * Retorno: ponteiro para a fila criada (tipo 'Fila*') ou NULL em caso de erro.
 */
Fila* cria_Fila()
{
	Fila* fi = (Fila*) malloc(sizeof(struct fila));
	if (fi != NULL)
	{
		fi->final = NULL; 
		fi->inicio = NULL;
		fi->qtd = 0;
	}
	return fi;
}

/*
 * libera_Fila
 * Libera toda a memória ocupada pela fila e seus elementos.
 * Parâmetro: 'fi' - ponteiro para a fila a ser liberada.
 * Não retorna valor.
 */
void libera_Fila (Fila* fi)
{
	if (fi != NULL)
	{
		Elem* no;
		while (fi->inicio != NULL) 
		{
			no = fi->inicio;
			fi->inicio = fi->inicio->prox;
			free(no);
		}
		free(fi);
	}
}

/*
 * tamanho_Fila
 * Retorna o número de elementos atualmente na fila.
 * Parâmetro: 'fi' - ponteiro para a fila.
 * Retorno: inteiro com a quantidade de elementos (0 se 'fi' for NULL).
 */
int tamanho_Fila(Fila* fi)
{
	if (fi == NULL)
		return 0;
	return fi->qtd;
}

/*
 * Fila_cheia
 * Como a fila é dinâmica, ela não fica "cheia" sob condições normais.
 * Parâmetro: 'fi' - ponteiro para a fila.
 * Retorno: sempre 0 (não usada nesta implementação).
 */
int Fila_cheia(Fila* fi)
{
	return 0;
}

/*
 * Fila_vazia
 * Verifica se a fila está vazia.
 * Parâmetro: 'fi' - ponteiro para a fila.
 * Retorno: 1 se vazia, 0 se não vazia, -1 se 'fi' for NULL.
 */
int Fila_vazia(Fila* fi)
{
	if (fi == NULL)
		return -1;
	if (fi->inicio == NULL)
		return 1;
	return 0;
}

/*
 * insere_Fila
 * Insere um novo elemento no final da fila.
 * Parâmetros: 'fi' - ponteiro para a fila; 'al' - registro do aluno a inserir.
 * Retorno: 1 em sucesso, 0 em erro (fila NULL ou falha de alocação).
 */
int insere_Fila(Fila* fi, struct aluno al)
{
	if (fi == NULL)
		return 0;
	Elem *no = (Elem*) malloc(sizeof(Elem));
	if(no == NULL)
		return 0;
	no->dados = al;
	no->prox = NULL;
	if (fi->final == NULL)
		fi->inicio = no;
	else
		fi->final->prox = no;
	fi->final = no;
	fi->qtd++;
	return 1;
}

/*
 * remove_Fila
 * Remove o elemento no início da fila (FIFO) e libera sua memória.
 * Parâmetro: 'fi' - ponteiro para a fila.
 * Retorno: 1 em sucesso, 0 em erro (fila NULL ou vazia).
 */
int remove_Fila(Fila* fi)
{
	if (fi == NULL)
		return 0;
	if (fi->inicio == NULL)
		return 0;
	Elem *no = fi->inicio;
	fi->inicio = fi->inicio->prox;
	free(no);
	if (fi->inicio == NULL)
		fi->final = NULL;
	fi->qtd--;
	return 1;
}

/*
 * consulta_Fila
 * Consulta (sem remover) o elemento no início da fila.
 * Parâmetros: 'fi' - ponteiro para a fila; 'al' - ponteiro onde será copiado o registro do aluno.
 * Retorno: 1 em sucesso, 0 em erro (fila NULL ou vazia).
 */
int consulta_Fila(Fila* fi, struct aluno *al)
{
	if (fi == NULL)
		return 0;
	if (fi->inicio == NULL)
		return 0;
	*al = fi->inicio->dados;
	return 1;
}

/*
 * imprime_Fila
 * Imprime os dados do elemento no início da fila.
 * Parâmetro: 'fi' - ponteiro para a fila.
 * Observação: imprime apenas o primeiro elemento (topo/consultado), não todo o conteúdo.
 */
void imprime_Fila(Fila* fi)
{
	if(fi == NULL)
		return;
    printf("Matricula: %d\n", fi->inicio->dados.matricula);
    printf("Nome: %s\n", fi->inicio->dados.nome);
    printf("Notas: %.2f %.2f %.2f\n", fi->inicio->dados.n1,
                                      fi->inicio->dados.n2,
                                      fi->inicio->dados.n3);
    printf("-------------------------------\n");
}