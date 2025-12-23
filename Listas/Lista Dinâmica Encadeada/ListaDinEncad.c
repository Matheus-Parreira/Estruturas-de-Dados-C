#include <stdio.h>
#include <stdlib.h>
#include "ListaDinEncad.h"

struct elemento
{
    struct aluno dados;
    struct elemento *prox;
};

typedef struct elemento Elem;

/* Cria uma lista encadeada dinâmica vazia.
   Retorna um ponteiro para a estrutura Lista (inicialmente NULL).
   Em caso de falha na alocação, retorna NULL.
*/
Lista *cria_lista()
{
    Lista *li = (Lista*) malloc(sizeof(Lista));
    if(li != NULL)
        *li = NULL;
    return li;
}

/* Libera toda a memória utilizada pela lista.
   Percorre os nós liberando cada um e, ao final, libera o ponteiro da lista.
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
            free(no);;
        }
        free(li);
    }
}

/* Consulta um elemento pela posição.
   Se a posição existir copia os dados para al e retorna 1, caso contrário, 0.
   Parâmetros: li (ponteiro para lista), pos (posição), al (saída).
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

/* Consulta um elemento pela matrícula.
   Se encontrado, copia os dados para al e retorna 1, senão, retorna 0.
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

/* Insere um elemento ao final da lista.
   Retorna 1 em sucesso e 0 em falha (ponteiro inválido ou falha de alocação).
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
    }
    return 1;
}

/* Insere um elemento no início da lista.
   Retorna 1 em sucesso e 0 em caso de erro.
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
    *li = no;
    return 1;
}

/* Insere um elemento mantendo a lista ordenada por matricula.
   Se a lista estiver vazia insere como primeiro nó. Retorna 1 em sucesso.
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
        *li = no;
        return 1;
    }
    else
    { 
        Elem *ant, *atual = *li;
        while(atual != NULL && atual->dados.matricula < al.matricula)
        {
            ant = atual;
            atual = atual->prox;
        }
        if(atual == *li)
        {
            no->prox = (*li);
            *li = no;
        }
        else
        {
            no->prox = atual;
            ant->prox = no;
        }
        return 1;
    }
}

/* Remove um elemento pela matrícula.
   Retorna 1 se um nó foi removido, 0 se não encontrado ou lista inválida.
*/
int remove_lista(Lista *li, int mat)
{
    if(li == NULL || (*li) == NULL)
        return 0;
    Elem *ant, *no = *li;
    while(no != NULL && no->dados.matricula != mat)
    {
        ant = no;
        no = no->prox;
    }
    if(no == NULL)
        return 0;
    if(no == *li)
        *li = no->prox;
    else
        ant->prox = no->prox;
    free(no);
    return 1;
}

/* Remove o primeiro elemento da lista.
   Retorna 1 em sucesso, 0 se a lista for inválida ou vazia.
*/
int remove_lista_inicio(Lista *li)
{
    if(li == NULL || (*li) == NULL)
        return 0;
    Elem *no = *li;
    *li = no->prox;
    free(no);
    return 1;
}

/* Remove o último elemento da lista.
   Retorna 1 em sucesso, 0 se lista inválida ou vazia.
*/
int remove_lista_final(Lista *li)
{
    if(li == NULL || (*li) == NULL)
        return 0;
    Elem *ant, *no = *li;
    while(no->prox != NULL)
    {
        ant = no;
        no = no->prox;
    }
    if(no == (*li))
        *li = no->prox;
    else
        ant->prox = no->prox;
    free(no);
    return 1;
}

/* Retorna o número de elementos da lista.
   Se li for NULL, retorna 0.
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

/* Em listas encadeadas dinâmicas, a lista nunca está 'cheia', a não ser
   que o sistema fique sem memória. Esta função retorna 0 sempre.
*/
int lista_cheia(Lista *li)
{
    return 0;
}

/* Verifica se a lista está vazia.
   Retorna 1 se vazia (ou ponteiro inválido), 0 caso contrário.
*/
int lista_vazia(Lista *li)
{
    if(li == NULL || *li == NULL)
        return 1;
    return 0;
}

/* Imprime todos os elementos da lista.
   Para cada aluno, mostra matrícula, nome e notas.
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
