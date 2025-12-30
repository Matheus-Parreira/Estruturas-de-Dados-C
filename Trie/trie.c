#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "trie.h"

struct NO
{
    char letra;
    bool fimpalavra;
    struct NO* filhos[26];
};

/*
 * cria_NO: aloca e inicializa um nó da Trie.
 * - Inicializa todos os ponteiros filhos para NULL,
 *   define `fimpalavra` como false e `letra` como '\0'.
 * - Retorna um ponteiro para o nó criado ou NULL em caso de falha de alocação.
 */
struct NO* cria_NO()
{
    struct NO* no = (struct NO*) malloc(sizeof(struct NO));
    if(no == NULL)
        return NULL;

    no->fimpalavra = false;
    no->letra = '\0';
    for (int i = 0; i < 26; i++)
        no->filhos[i] = NULL;

    return no;
}

/*
 * cria_Trie: cria e inicializa a raiz da Trie.
 * - Aloca espaço para o ponteiro raiz e cria um nó vazio como conteúdo.
 * - Retorna o ponteiro para a raiz (do tipo `Trie*`) ou NULL em caso de erro.
 */
Trie* cria_Trie()
{
    Trie* raiz = (Trie*) malloc(sizeof(Trie));
    if(raiz == NULL)
        return NULL;
    
    *raiz = cria_NO();

    if(*raiz == NULL)
    {
        free(raiz);
        return NULL;
    }    

    return raiz;
}

/*
 * verifica_palavra: valida uma string para inserção/consulta.
 * - Retorna false se a string for NULL, vazia ou contiver
 *   caracteres não-alfabéticos.
 */
bool verifica_palavra(char* palavra)
{
    if(palavra == NULL || palavra[0] == '\0')
        return false;

    unsigned char p;
    int tam = strlen(palavra);
    for(int i = 0; i < tam; i++)
    {
        p = (unsigned char) palavra[i];
        if(!((p >= 'A' && p <= 'Z') || (p >= 'a' && p <= 'z')))
            return false;
    }
    return true;
}

/*
 * pos_letra: converte uma letra para o índice correspondente
 * no array `filhos` (0..25).
 * - Usa `tolower` e subtrai 'a' para obter a posição.
 */
int pos_letra(char letra)
{
    int pos = tolower((unsigned char) letra) - 'a';
    return pos;
}

/*
 * insere_Trie: insere uma palavra na Trie.
 * - Retorna 1 em sucesso e 0 em erro (raiz inválida ou palavra inválida
 *   ou falha de alocação).
 */
int insere_Trie(Trie* raiz, char* palavra)
{
    if(raiz == NULL || *raiz == NULL || verifica_palavra(palavra) == false)
        return 0;
    
    struct NO* atual = *raiz;
    int pos, tam = strlen(palavra);

    for(int i = 0; i < tam; i++)
    {
        pos = pos_letra(palavra[i]);

        if(atual->filhos[pos] == NULL)
        {
            atual->filhos[pos] = cria_NO();
            if(atual->filhos[pos] == NULL)
                return 0;   
        }
            
        atual->filhos[pos]->letra = tolower((unsigned char) palavra[i]);
        atual = atual->filhos[pos];
    }

    atual->fimpalavra = true;
    return 1;
}

/*
 * consulta_Trie: verifica se uma palavra está presente na Trie.
 * - Percorre os nós conforme as letras; retorna 1 se a palavra existir
 *   e for marcada como fim de palavra, caso contrário retorna 0.
 */
int consulta_Trie(Trie* raiz, char* palavra)
{
    if(raiz == NULL || *raiz == NULL || verifica_palavra(palavra) == false)
        return 0;

    struct NO* atual = *raiz;
    int pos, tam = strlen(palavra);

    for(int i = 0; i < tam; i++)
    {
        pos = pos_letra(palavra[i]);

        if(atual->filhos[pos] == NULL)
            return 0;

        atual = atual->filhos[pos];
    }

    if(atual->fimpalavra == true)
        return 1;
    else
        return 0;
}

/*
 * remover_NO: libera um nó (`struct NO*`) e seta o ponteiro para NULL.
 */
void remover_NO(struct NO** no)
{
    free(*no);
    *no = NULL;
}

/*
 * verificar_remocao: função recursiva auxiliar para remoção de palavra.
 * - Percorre até o fim da palavra, desmarca `fimpalavra` e deleta nós
 *   que não são mais necessários (nós sem filhos e não fim de palavra).
 * - Retorna 1 se o nó atual foi removido, 0 caso contrário.
 */
int verificar_remocao(struct NO** no, char* palavra, int pos, int tam)
{
    if(no == NULL || *no == NULL)
        return 0;

    struct NO* atual = *no;
	if(pos + 1 < tam)
        verificar_remocao(&atual->filhos[pos_letra(palavra[pos + 1])], palavra, pos + 1, tam);
	else
        atual->fimpalavra = false;

	int cont = 0;
	for(int i = 0; i < 26; i++)
	{
		if(atual->filhos[i] != NULL)
			cont++;
	}

	if(cont == 0 && atual->fimpalavra == false)
	{
		remover_NO(no);
		return 1;
	}

	return 0;
}

/*
 * remove_palavra: remove uma palavra da Trie se estiver presente.
 * - Primeiro valida se a palavra existe; em caso positivo, chama a
 *   rotina recursiva de remoção e retorna 1. Caso contrário retorna 0.
 */
int remove_palavra(Trie* raiz, char* palavra)
{
    if(consulta_Trie(raiz, palavra) == 0)
        return 0;

	int tam = strlen(palavra);
    verificar_remocao(&((*raiz)->filhos[pos_letra(palavra[0])]), palavra, 0, tam);
    return 1;
}

/*
 * remocao_rec: libera recursivamente todos os nós da Trie a partir de
 * do nó `atual` (pós-ordem).
 */
void remocao_rec(struct NO* atual)
{
    if(atual == NULL)
        return;

    for(int i = 0; i < 26; i++)
    {
        if(atual->filhos[i] != NULL)
            remocao_rec(atual->filhos[i]);
    }
    free(atual);
}

/*
 * libera_Trie: libera toda a memória associada à Trie e à própria raiz.
 */
void libera_Trie(Trie* raiz)
{
    if(raiz == NULL)
        return;
    
    remocao_rec(*raiz);
    free(raiz);
}

/*
 * estaVazia_Trie: verifica se a Trie está vazia (sem filhos na raiz).
 * - Retorna 1 se vazia, 0 caso contrário.
 */
int estaVazia_Trie(Trie* raiz)
{
    int cont = 0;
    for(int i = 0; i < 26; i++)
    {
        if((*raiz)->filhos[i] != NULL)
            cont++;
    }
    if(cont == 0)
        return 1;
    else
        return 0;
}

/*
 * total_palavra: percorre recursivamente a Trie contando quantas palavras
 * estão armazenadas (incrementa `*qtd` para cada nó marcado como fim de palavra).
 */
void total_palavra(struct NO* atual, int* qtd)
{
    struct NO* prox;
    for(int i = 0; i < 26; i++)
    {
        prox = atual->filhos[i];
        if(prox != NULL)
        {
            if(prox->fimpalavra == true)
                *qtd = *qtd + 1;
            total_palavra(prox, qtd);
        }
    }
}

/*
 * imprime_rec: rotina recursiva que constrói e imprime todas as palavras
 * armazenadas na subtrie começando em `atual`.
 * - `plvra` é o buffer onde a palavra parcial é construída e `prof`
 *   indica a posição atual no buffer.
 */
void imprime_rec(struct NO* atual, char* plvra, int prof)
{
    if(atual == NULL)
        return;

    for(int i = 0; i < 26; i++)
    {
        struct NO *prox = atual->filhos[i];
        if(prox != NULL)
        {
            plvra[prof] = prox->letra;
            plvra[prof + 1] = '\0';

            if(prox->fimpalavra)
                printf("%s\n", plvra);

            imprime_rec(prox, plvra, prof + 1);
        }
    }
}

/*
 * imprime_Trie: impressao das palavras contidas na Trie.
 * - Prepara um buffer e chama a função recursiva `imprime_rec`.
 */
void imprime_Trie(Trie *raiz)
{
    if (raiz == NULL || *raiz == NULL)
        return;

    char plvra[50];
    plvra[0] = '\0';
    int qtd_pal = 0;
    imprime_rec(*raiz, plvra, 0);
}