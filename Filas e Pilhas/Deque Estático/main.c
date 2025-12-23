#include <stdio.h>
#include<stdlib.h>
#include "DequeEstatico.h"

int main()
{
	struct aluno a[4] = {{2,"Andre",9.5,7.8,8.5},
                        {4,"Ricardo",7.5,8.7,6.8},
                        {1,"Bianca",9.7,6.7,8.4},
                        {3,"Ana",5.7,6.1,7.4}};

    Deque *dq = cria_Deque();
    printf("Tamanho: %d\n\n\n\n", tamanho_Deque(dq));
	
	int i;
    for(i=0; i < 4; i++)
	{
		if(i < 2)
			insereFinal_Deque(dq, a[i]);
		else
			insereInicio_Deque(dq, a[i]);
	}
        
	//imprime_Deque(dq);  

    printf("\n\n\n\nTamanho: %d\n", tamanho_Deque(dq));

    for(i=0; i < 4; i++)
	{
		if(i<2)
			removeInicio_Deque(dq);
		else
			removeFinal_Deque(dq);
		printf("Tamanho: %d\n\n\n\n", tamanho_Deque(dq));
		//imprime_Deque(dq); 
    }

    libera_Deque(dq);
    system("pause");
    return 0;
} 