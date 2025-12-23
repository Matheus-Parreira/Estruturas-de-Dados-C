struct aluno
{
    int matricula;
    char nome[30];
    float n1,n2,n3;
}; // Definindo o tipo de dado que será armazenado na lista (struct aluno);

typedef struct elemento* Lista; // Usaremos o nome Lista para o tipo de dado dela (struct elemento*);
/* Incluimos um ponteiro no tipo de dado da lista, pois agora trabalharemos com ponteiros para ponteiros;
Dessa forma, "esconderemos" um dos ponteiros do usuário, nos assim permitindo usar as mesmas notações 
(parâmetros nas funções) do que na lista sequêncial; */

Lista *cria_lista();
void libera_lista(Lista *li);
int insere_lista_final(Lista *li, struct aluno al);
int insere_lista_inicio(Lista *li, struct aluno al);
int insere_lista_ordenada(Lista *li, struct aluno al);
int remove_lista(Lista *li, int mat);
int remove_lista_inicio(Lista *li);
int remove_lista_final(Lista *li);
int tamanho_lista(Lista *li);
int lista_vazia(Lista *li);
int lista_cheia(Lista *li);
void imprime_lista(Lista *li);
int consulta_lista_mat(Lista* li, int mat, struct aluno *al);
int consulta_lista_pos(Lista* li, int pos, struct aluno *al);
