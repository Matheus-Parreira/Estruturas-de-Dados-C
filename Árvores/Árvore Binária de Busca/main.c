#include <stdio.h>
#include <stdlib.h>
#include "ABB.h"

void menu()
{
    printf("\n=== MENU ===\n");
    printf("1. Inserir valor na árvore\n");
    printf("2. Remover valor da árvore\n");
    printf("3. Consultar valor na árvore\n");
    printf("4. Verificar se a árvore está vazia\n");
    printf("5. Calcular a altura da árvore\n");
    printf("6. Contar o total de nós\n");
    printf("7. Imprimir percurso em pré-ordem\n");
    printf("8. Imprimir percurso em ordem\n");
    printf("9. Imprimir percurso em pós-ordem\n");
    printf("0. Sair\n");
    printf("Escolha uma opção: ");
}

int main()
{
    ArvBin *raiz = cria_ArvBin();
    int opcao, valor;

    do
    {
        menu();
        scanf("%d", &opcao);

        switch(opcao)
        {
        case 1:
            printf("Digite o valor a ser inserido: ");
            scanf("%d", &valor);
            if(insere_ArvBin(raiz, valor))
                printf("Valor inserido com sucesso!\n");
            else
                printf("Falha ao inserir valor!\n");
        break;
        case 2:
            printf("Digite o valor a ser removido: ");
            scanf("%d", &valor);
            if(remove_ArvBin(raiz, valor))
                printf("Valor removido com sucesso!\n");
            else
                printf("Valor não encontrado na árvore!\n");
        break;
        case 3:
            printf("Digite o valor a ser consultado: ");
            scanf("%d", &valor);
            if(consulta_ArvBin(raiz, valor))
                printf("Valor encontrado na árvore.\n");
            else
                printf("Valor não encontrado na árvore.\n");
        break;
        case 4:
            if(estaVazia_ArvBin(raiz))
                printf("A árvore está vazia.\n");
            else
                printf("A árvore não está vazia.\n");
        break;
        case 5:
            printf("A altura da árvore é: %d\n", altura_ArvBin(raiz));
        break;
        case 6:
            printf("Total de nós na árvore: %d\n", totalNO_ArvBin(raiz));
        break;
        case 7:
            printf("Percurso em pré-ordem:\n");
            preOrdem_ArvBin(raiz);
        break;
        case 8:
            printf("Percurso em ordem:\n");
            emOrdem_ArvBin(raiz);
        break;
        case 9:
            printf("Percurso em pós-ordem:\n");
            posOrdem_ArvBin(raiz);
        break;
        case 0:
            printf("Encerrando o programa...\n");
        break;
        default:
            printf("Opção inválida! Tente novamente.\n");
        }
    } 
    while(opcao != 0);

    libera_ArvBin(raiz);
    return 0;
}