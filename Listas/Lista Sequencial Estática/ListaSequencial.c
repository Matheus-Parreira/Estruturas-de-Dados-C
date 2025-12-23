#include <stdio.h>
#include <stdlib.h>
#include "ListaSequencial.h"

/*
 * Estrutura 'Lista':
 * - qtd: quantidade atual de elementos na lista.
 * - dados: array estático que armazena até MAX elementos do tipo struct aluno.
 * A lista é estática (capacidade fixa) e indexada a partir de 0 internamente.
 */
struct lista
{
    int qtd;
    struct aluno dados[MAX];
};

/*
 * cria_lista
 * Aloca e inicializa uma lista vazia.
 * Retorno: ponteiro para Lista alocada, ou NULL se a alocação falhar.
 */
Lista* cria_lista()
{
    Lista *li;
    li = (Lista*) malloc(sizeof(struct lista));
    if (li != NULL)
        li->qtd = 0;
	return li;
}

/*
 * libera_lista
 * Libera a memória alocada para a lista.
 * Parâmetro: li - ponteiro para a lista previamente criada.
 * Não retorna valor.
 */
void libera_lista(Lista *li)
{
    free(li);
}

/*
 * consulta_lista_pos
 * Consulta um elemento pela posição na lista.
 * Parâmetros:
 * - li: ponteiro para a lista.
 * - pos: posição desejada, começando em 1.
 * - al: ponteiro onde será copiado o aluno encontrado.
 * Retorno: 1 se sucesso (posição válida), 0 caso contrário.
 */
int consulta_lista_pos(Lista *li, int pos, struct aluno *al)
{
    if (li == NULL || pos <= 0 || pos > li->qtd)
        return 0;
    *al = li->dados[pos - 1];
	return 1;
}

/*
 * consulta_lista_mat
 * Procura um elemento pela matrícula na lista.
 * Parâmetros:
 * - li: ponteiro para a lista.
 * - mat: matrícula a ser buscada.
 * - al: ponteiro onde será copiado o aluno encontrado.
 * Retorno: 1 se encontrado, 0 caso contrário.
 */
int consulta_lista_mat(Lista *li, int mat, struct aluno *al)
{
    if (li == NULL)
        return 0;
	int i = 0;
    while (i < li->qtd && li->dados[i].matricula != mat)
        i++;
    if (i == li->qtd)
        return 0; 
	*al = li->dados[i];
    return 1;
}

/*
 * insere_lista_final
 * Insere um elemento no final da lista.
 * Retorno: 1 se inserido com sucesso, 0 se lista nula ou cheia.
 * Complexidade: O(1).
 */
int insere_lista_final(Lista *li, struct aluno al)
{
    if (li == NULL || li->qtd == MAX)
        return 0;
	li->dados[li->qtd] = al;
    li->qtd++;
    return 1;
}

/*
 * insere_lista_inicio
 * Insere um elemento no início da lista.
 * Move todos os elementos uma posição para a direita.
 * Retorno: 1 se sucesso, 0 se lista nula ou cheia.
 * Complexidade: O(n).
 */
int insere_lista_inicio(Lista *li, struct aluno al)
{
    if (li == NULL || li->qtd == MAX)
        return 0;
	int i;
    for (i = li->qtd - 1; i >= 0; i--)
        li->dados[i + 1] = li->dados[i];
	li->dados[0] = al;
    li->qtd++;
    return 1;
}

/*
 * insere_lista_ordenada
 * Insere um elemento mantendo a lista ordenada pela matrícula.
 * Encontra a posição correta e desloca elementos para a direita.
 * Retorno: 1 se inserido, 0 se lista nula ou cheia.
 * Complexidade: O(n).
 */
int insere_lista_ordenada(Lista *li, struct aluno al)
{
    if (li == NULL || li->qtd == MAX)
        return 0;
	int k, i = 0;
    while (i < li->qtd && li->dados[i].matricula < al.matricula)
        i++;
    for (k = li->qtd - 1; k >= i; k--)
        li->dados[k + 1] = li->dados[k];
	li->dados[i] = al;
    li->qtd++;
    return 1;
}

/*
 * remove_lista
 * Remove um elemento com a matrícula mat mantendo a ordem.
 * Desloca elementos à esquerda para preencher o espaço.
 * Retorno: 1 se removido, 0 se lista nula, vazia ou matrícula não encontrada.
 * Complexidade: O(n).
 */
int remove_lista(Lista *li, int mat)
{
    if (li == NULL || li->qtd == 0)
        return 0;
	int k, i = 0;
    while (i < li->qtd && li->dados[i].matricula != mat)
        i++;
    if (i == li->qtd)
        return 0;
	for (k = i; k < li->qtd - 1; k++)
        li->dados[k] = li->dados[k + 1];
    li->qtd--;
    return 1;
}

/*
 * remove_lista_otimizado
 * Remove um elemento com a matrícula mat sem manter a ordem.
 * Substitui o elemento removido pelo último elemento e decrementa qtd.
 * Retorno: 1 se removido, 0 se lista nula, vazia ou matrícula não encontrada.
 * Complexidade: O(1) após localizar o índice, busca O(n) para localizar.
 */
int remove_lista_otimizado(Lista *li, int mat)
{
    if (li == NULL || li->qtd == 0)
        return 0;
	int i = 0;
    while (i < li->qtd && li->dados[i].matricula != mat)
        i++;
    if (i == li->qtd)
        return 0;
	li->qtd--;
    li->dados[i] = li->dados[li->qtd];
    return 1;
}

/*
 * remove_lista_inicio
 * Remove o primeiro elemento da lista e desloca os demais para a esquerda.
 * Retorno: 1 se sucesso, 0 se lista nula ou vazia.
 * Complexidade: O(n).
 */
int remove_lista_inicio(Lista *li)
{
    if (li == NULL || li->qtd == 0)
        return 0;
	int k;
    for (k = 0; k < li->qtd - 1; k++)
        li->dados[k] = li->dados[k + 1];
    li->qtd--;
    return 1;
}

/*
 * remove_lista_final
 * Remove o último elemento da lista (simples decremento da contagem).
 * Retorno: 1 se sucesso, 0 se lista nula ou vazia.
 * Complexidade: O(1).
 */
int remove_lista_final(Lista *li)
{
    if (li == NULL || li->qtd == 0)
        return 0;    
	li->qtd--;
    return 1;
}

/*
 * tamanho_lista
 * Retorna a quantidade de elementos na lista.
 * Retorno: número de elementos ou -1 se a lista for NULL.
 */
int tamanho_lista(Lista *li)
{
    if (li == NULL)
        return -1;
    else
		return li->qtd;
}

/*
 * lista_cheia
 * Verifica se a lista atingiu sua capacidade máxima.
 * Retorno: 1 se cheia, 0 se não cheia, -1 se lista for NULL.
 */
int lista_cheia(Lista *li)
{
    if (li == NULL)
        return -1;
    return (li->qtd == MAX);
}

/*
 * lista_vazia
 * Verifica se a lista está vazia.
 * Retorno: 1 se vazia, 0 se não vazia, -1 se lista for NULL.
 */
int lista_vazia(Lista *li)
{
    if (li == NULL)
        return -1;
    return (li->qtd == 0);
}

/*
 * imprime_lista
 * Imprime os dados de todos os elementos presentes na lista.
 * Não retorna valor. Se a lista for NULL, a função retorna imediatamente.
 */
void imprime_lista(Lista *li)
{
    if (li == NULL)
        return;
	int i;
    for (i = 0; i < li->qtd; i++)
	{
        printf("Matricula: %d\n", li->dados[i].matricula);
        printf("Nome: %s\n", li->dados[i].nome);
        printf("Notas: %.2f %.2f %.2f\n", li->dados[i].n1,
                                          li->dados[i].n2,
                                          li->dados[i].n3);
        printf("-------------------------------\n");
    }
}