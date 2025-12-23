#include <stdio.h>
#include <stdlib.h>
#include "PilhaEstatica.h"

struct pilha
{
    int qtd;
    struct aluno dados[MAX];
};

/* Cria uma nova pilha estática na heap.
   Retorna um ponteiro para a pilha alocada ou NULL em caso de falha.
   Inicializa o campo 'qtd' com 0 indicando pilha vazia.
*/
Pilha* cria_Pilha()
{
    Pilha *pi;
    pi = (Pilha*) malloc(sizeof(struct pilha));
    if(pi != NULL)
        pi->qtd = 0;
    return pi;
}

/* Libera a memória alocada para a pilha.
   Se 'pi' for NULL, a função não faz nada.
*/
void libera_Pilha(Pilha* pi)
{
    free(pi);
}

/* Consulta o elemento do topo da pilha sem removê-lo.
   Copia o elemento do topo para 'al'.
   Retorna 1 em sucesso ou 0 se 'pi' for NULL ou a pilha estiver vazia.
*/
int consulta_topo_Pilha(Pilha* pi, struct aluno *al)
{
    if(pi == NULL || pi->qtd == 0)
        return 0;
    *al = pi->dados[pi->qtd-1];
    return 1;
}

/* Insere um novo elemento 'al' no topo da pilha.
   Retorna 1 em sucesso, 0 se 'pi' for NULL ou a pilha estiver cheia.
*/
int insere_Pilha(Pilha* pi, struct aluno al)
{
    if(pi == NULL)
        return 0;
    if(pi->qtd == MAX)
        return 0;
    pi->dados[pi->qtd] = al;
    pi->qtd++;
    return 1;
}

/* Remove o elemento do topo da pilha.
   Retorna 1 em sucesso, 0 se 'pi' for NULL ou a pilha estiver vazia.
*/
int remove_Pilha(Pilha* pi)
{
    if(pi == NULL || pi->qtd == 0)
        return 0;
    pi->qtd--;
    return 1;
}

/* Retorna o número de elementos atualmente na pilha.
   Retorna -1 se 'pi' for NULL.
*/
int tamanho_Pilha(Pilha* pi)
{
    if(pi == NULL)
        return -1;
    else
        return pi->qtd;
}

/* Verifica se a pilha está cheia.
   Retorna 1 se cheia, 0 se não, e -1 se 'pi' for NULL.
*/
int Pilha_cheia(Pilha* pi)
{
    if(pi == NULL)
        return -1;
    return (pi->qtd == MAX);
}

/* Verifica se a pilha está vazia.
   Retorna 1 se vazia, 0 se não, e -1 se 'pi' for NULL.
*/
int Pilha_vazia(Pilha* pi)
{
    if(pi == NULL)
        return -1;
    return (pi->qtd == 0);
}

/* Imprime os elementos da pilha do topo para a base.*/
void imprime_Pilha(Pilha* pi){
    if(pi == NULL)
        return;
    int i;
    for(i=pi->qtd-1; i >=0; i--){
        printf("Matricula: %d\n",pi->dados[i].matricula);
        printf("Nome: %s\n",pi->dados[i].nome);
        printf("Notas: %f %f %f\n",pi->dados[i].n1,
                                   pi->dados[i].n2,
                                   pi->dados[i].n3);
        printf("-------------------------------\n");
    }
}