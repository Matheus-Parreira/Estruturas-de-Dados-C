struct aluno // Estrutura que define os dados de cada aluno;
{
	int matricula;
	char nome[30];
	float n1, n2, n3;
};

typedef struct elemento* Lista; // Nome que será usado para declarar ponteiros para um elemento;

// Definição das funções
Lista* cria_lista();
void libera_lista(Lista* li);
int tamanho_lista(Lista *li);
int lista_cheia(Lista *li);
int lista_vazia(Lista *li);
int insere_lista_inicio(Lista* li, struct aluno al);
int insere_lista_final(Lista* li, struct aluno al);
int insere_lista_ordenada(Lista* li, struct aluno al);
int remove_lista_inicio(Lista* li);
int remove_lista_final(Lista* li);
int remove_lista(Lista* li, int mat);
int busca_lista_pos(Lista *li, int pos, struct aluno *al);
int busca_lista_mat(Lista *li, int mat, struct aluno *al);
void imprime_lista(Lista *li);