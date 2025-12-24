#include <stdio.h>
#include <stdlib.h>
#include "TabelaHash.h"

int main()
{
    struct aluno a[4] = {{2,"Andre",9.5,7.8,8.5},
                         {4,"Ricardo",7.5,8.7,6.8},
                         {1,"Bianca",9.7,6.7,8.4},
                         {3,"Ana",5.7,6.1,7.4}};

    Hash *ha1 = criaHash(11);
    Hash *ha2 = criaHash(11);
    int i;
    struct aluno aux;

    printf("=== Hash (Sem Colisão) ===\n");
    for(i = 0; i < 4; i++)
        insereHash_SemColisao(ha1, a[i]);

    for(i = 0; i < 4; i++){
        if(buscaHash_SemColisao(ha1, a[i].matricula, &aux))
            printf("Encontrado: %d - %s\n", aux.matricula, aux.nome);
        else
            printf("Matrícula %d não encontrada\n", a[i].matricula);
    }

    printf("\n=== Hash (Endereçamento Aberto) ===\n");
    for(i = 0; i < 4; i++)
        insereHash_EnderAberto(ha2, a[i]);

    // Busca existente
    if(buscaHash_EnderAberto(ha2, 3, &aux))
        printf("Encontrado: %d - %s\n", aux.matricula, aux.nome);
    else
        printf("Matrícula 3 não encontrada\n");

    // Busca inexistente
    if(!buscaHash_EnderAberto(ha2, 10, &aux))
        printf("Matrícula 10 não encontrada\n");

    liberaHash(ha1);
    liberaHash(ha2);

    system("pause");
    return 0;
}
