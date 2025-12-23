#define MAX 100 // Definição do tamanho máximo da lista

struct aluno // Estrutura que representa um aluno, contendo matrícula, nome e três notas
{
    int matricula;  // Identificação única do aluno
    char nome[30];  // Nome do aluno (máximo de 30 caracteres)
    float n1, n2, n3;  // Notas do aluno
};

typedef struct lista Lista; // Definição opaca da estrutura da lista (implementação escondida no arquivo .c)

Lista* cria_lista();

void libera_lista(Lista *li);
int consulta_lista_pos(Lista *li, int pos, struct aluno *al);
int consulta_lista_mat(Lista *li, int mat, struct aluno *al);
int insere_lista_final(Lista *li, struct aluno al);
int insere_lista_inicio(Lista *li, struct aluno al);
int insere_lista_ordenada(Lista *li, struct aluno al);
int remove_lista(Lista *li, int mat);
int remove_lista_inicio(Lista *li);
int remove_lista_final(Lista *li);
int tamanho_lista(Lista *li);
int lista_cheia(Lista *li);
int lista_vazia(Lista *li);
void imprime_lista(Lista *li);
int remove_lista_otimizado(Lista *li, int mat);
