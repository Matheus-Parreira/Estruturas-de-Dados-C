#include <stdio.h>
#include <stdlib.h>
#include "PilhaDin.h"

struct elemento
{
    struct aluno dados;
    struct elemento *prox;
};
typedef struct elemento Elem;

/* Cria e inicializa uma pilha dinâmica.
 * Retorno: ponteiro para uma 'Pilha' alocada e inicializada.
 * Em caso de falha na alocação, retorna NULL.
 */
Pilha* cria_Pilha()
{
    Pilha* pi = (Pilha*) malloc(sizeof(Pilha));
    if(pi != NULL)
        *pi = NULL;
    return pi;
}

/* Libera todos os nós da pilha e a própria estrutura.
 * Parâmetro: 'pi' - ponteiro para a pilha a ser liberada.
 * Não retorna valor.
 */
void libera_Pilha(Pilha* pi)
{
    if(pi != NULL){
        Elem* no;
        while((*pi) != NULL){
            no = *pi;
            *pi = (*pi)->prox;
            free(no);
        }
        free(pi);
    }
}

/* Consulta o elemento no topo da pilha sem removê-lo.
 * Parâmetros: 'pi' - ponteiro para a pilha; 'al' - saída com os dados do topo.
 * Retorno: 1 se sucesso (topo em 'al'), 0 em caso de pilha vazia ou inválida.
 */
int consulta_topo_Pilha(Pilha* pi, struct aluno *al)
{
    if(pi == NULL)
        return 0;
    if((*pi) == NULL)
        return 0;
    *al = (*pi)->dados;
    return 1;
}

/* Insere (empilha) um novo elemento no topo da pilha.
 * Parâmetros: 'pi' - ponteiro para a pilha; 'al' - dados a inserir.
 * Retorno: 1 se inserido com sucesso, 0 em caso de erro ou pilha inválida.
 */
int insere_Pilha(Pilha* pi, struct aluno al)
{
    if(pi == NULL)
        return 0;
    Elem* no;
    no = (Elem*) malloc(sizeof(Elem));
    if(no == NULL)
        return 0;
    no->dados = al;
    no->prox = (*pi);
    *pi = no;
    return 1;
}

/* Remove (desempilha) o elemento do topo da pilha.
 * Parâmetro: 'pi' - ponteiro para a pilha.
 * Retorno: 1 se removido com sucesso, 0 se pilha vazia ou inválida.
 */
int remove_Pilha(Pilha* pi)
{
    if(pi == NULL)
        return 0;
    if((*pi) == NULL)
        return 0;
    Elem *no = *pi;
    *pi = no->prox;
    free(no);
    return 1;
}

/* Retorna o número de elementos atualmente armazenados na pilha.
 * Parâmetro: 'pi' - ponteiro para a pilha.
 * Retorno: contador de elementos (0 se pilha inválida ou vazia).
 */
int tamanho_Pilha(Pilha* pi)
{
    if(pi == NULL)
        return 0;
    int cont = 0;
    Elem* no = *pi;
    while(no != NULL){
        cont++;
        no = no->prox;
    }
    return cont;
}

/* Verifica se a pilha está cheia.
 * Como a pilha é dinâmica, esta implementação sempre retorna 0 (não cheia).
 * Parâmetro: 'pi' - ponteiro para a pilha.
 * Retorno: 0 (sempre não cheia) para pilhas dinâmicas.
 */
int Pilha_cheia(Pilha* pi)
{
    return 0;
}

/* Verifica se a pilha está vazia.
 * Parâmetro: 'pi' - ponteiro para a pilha.
 * Retorno: 1 se vazia ou inválida, 0 caso contrário.
 */
int Pilha_vazia(Pilha* pi)
{
    if(pi == NULL)
        return 1;
    if(*pi == NULL)
        return 1;
    return 0;
}

/* Imprime todos os elementos da pilha do topo até o fundo.
 * Parâmetro: 'pi' - ponteiro para a pilha.
 * Não retorna valor; apenas exibe os dados no console.
 */
void imprime_Pilha(Pilha* pi)
{
    if(pi == NULL)
        return;
    Elem* no = *pi;
    while(no != NULL){
        printf("Matricula: %d\n",no->dados.matricula);
        printf("Nome: %s\n",no->dados.nome);
        printf("Notas: %f %f %f\n",no->dados.n1,
                                   no->dados.n2,
                                   no->dados.n3);
        printf("-------------------------------\n");
        no = no->prox;
    }
}