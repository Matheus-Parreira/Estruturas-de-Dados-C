#include <stdio.h>
#include <stdlib.h>
#include "ArvoreAVL.h"

int main()
{
    ArvAVL* avl;
    int res, i;

    // Define um conjunto de dados para inserir na árvore
    // Experimente com diferentes conjuntos para ver como as rotações funcionam
    // int N = 10, dados[10] = {50,25,10,5,7,3,30,20,8,15}; // Um conjunto de exemplo
    // int N = 11, dados[11] = {50,25,10,5,5,7,3,30,20,8,15}; // Exemplo com valor duplicado
    int N = 10, dados[10] = {1, 2, 3, 10, 4, 5, 9, 7, 8, 6}; // Exemplo que deve gerar várias rotações

    avl = cria_ArvAVL();

    printf("--- Inserindo elementos ---\n");
    for(i = 0; i < N; i++)
    {
        printf("Inserindo: %d -> ", dados[i]);
        res = insere_ArvAVL(avl, dados[i]);
        if(res)
        {
            printf("Sucesso!\n");
        }
        else
        {
            printf("Falha (provavelmente duplicado ou erro de memoria)!\n");
        }
        // Descomente as linhas abaixo para ver a árvore após cada inserção
        // printf("\nEstado atual (Pre-Ordem):\n");
        // preOrdem_ArvAVL(avl);
        // printf("-------------------------\n");
    }

    printf("\n--- Árvore AVL após inserções (Em Ordem) ---\n");
    // Exibe a árvore em ordem, o que deve mostrar os elementos ordenados
    emOrdem_ArvAVL(avl);
    printf("\n\n");

    printf("--- Removendo elementos ---\n");

    // Demonstração de remoção de alguns elementos e o rebalanceamento

    // Remove 6
    printf("Removendo: 6\n");
    remove_ArvAVL(avl, 6);
    printf("\nÁrvore AVL após remover 6 (Em Ordem):\n");
    emOrdem_ArvAVL(avl);
    printf("\n\n");

    // Remove 7
    printf("Removendo: 7\n");
    remove_ArvAVL(avl, 7);
    printf("\nÁrvore AVL após remover 7 (Em Ordem):\n");
    emOrdem_ArvAVL(avl);
    printf("\n\n");

    // Remove 4
    printf("Removendo: 4\n");
    remove_ArvAVL(avl, 4);
    printf("\nÁrvore AVL após remover 4 (Em Ordem):\n");
    emOrdem_ArvAVL(avl);
    printf("\n\n");

    // É crucial liberar a memória alocada para evitar vazamentos de memória
    libera_ArvAVL(avl);
    printf("Árvore AVL liberada da memoria.\n");

    return 0;
}