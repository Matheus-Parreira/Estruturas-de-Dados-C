#include <stdio.h>
#include <stdlib.h>
#include "trie.h"

void menu()
{
    printf("\n=== MENU ===\n");
    printf("1. Inserir palavra na Trie\n");
    printf("2. Remover palavra da Trie\n");
    printf("3. Consultar valor na Trie\n");
    printf("4. Verificar se a Trie esta vazia\n");
    printf("5. Calcular a quantidade de palavras da Trie\n");
    printf("6. Exibir todas as palavras\n");
    printf("0. Sair\n");
    printf("Escolha uma opcao: ");
}

int main()
{
    Trie* raiz = cria_Trie();
    int opcao, qtd;
    char valor[50];

    do
    {
        menu();
        scanf("%d", &opcao);

        switch(opcao)
        {
        case 1:
            printf("Digite a palavra a ser inserida: ");
            scanf(" %s", valor);
            if(insere_Trie(raiz, valor))
                printf("Palavra %s inserida com sucesso!\n", valor);
            else
                printf("Falha na insercao!\n");
        break;
        case 2:
            printf("Digite a palavra a ser removida: ");
            scanf(" %s", valor);
            if(remove_palavra(raiz, valor))
                printf("Palavra %s removida com sucesso!\n", valor);
            else
                printf("Palavra nao encontrada na Trie.\n");
        break;
        case 3:
            printf("Digite a palavra a ser consultada: ");
            scanf(" %s", valor);
            if(consulta_Trie(raiz, valor))
                printf("Palavra %s encontrada na Trie\n", valor);
            else
                printf("Palavra nao encontrada na Trie.\n");
        break;
        case 4:
            if(estaVazia_Trie(raiz))
                printf("A Trie esta vazia.\n");
            else
                printf("A Trie nao esta vazia.\n");
        break;
        case 5:
            qtd = 0;
            total_palavra(*raiz, &qtd);
            if(qtd != 0)
                printf("Ha %i palavra(s) na Trie.\n", qtd);
            else
                printf("A Trie esta vazia.\n");
        break;
        case 6:
            if(!estaVazia_Trie(raiz))
                imprime_Trie(raiz);
            else
                printf("A trie esta vazia.\n");
        break;
        case 0:
            printf("Saindo...\n");
        break;
        default:
            printf("Opção invalida! Tente novamente.\n");
        break;
        }
    } 
    while (opcao != 0);
    
    libera_Trie(raiz);
    return 0;
}