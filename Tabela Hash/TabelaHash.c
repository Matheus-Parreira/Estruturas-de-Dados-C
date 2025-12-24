#include <stdlib.h>
#include <string.h>
#include "TabelaHash.h"

struct hash
{
    int qtd, TABLE_SIZE;
    struct aluno** itens;
};

/*
 * criaHash: aloca e inicializa uma tabela hash.
 * Parâmetros:
 *  - TABLE_SIZE: tamanho da tabela (número de posições).
 * Retorno:
 *  - ponteiro para a estrutura Hash alocada, ou NULL em caso de erro.
 */
Hash* criaHash(int TABLE_SIZE)
{
    Hash* ha = (Hash*) malloc(sizeof(Hash));
    if(ha != NULL)
    {
        int i;
        ha->TABLE_SIZE = TABLE_SIZE;
        ha->itens = (struct aluno**) malloc(TABLE_SIZE * sizeof(struct aluno*));
        if(ha->itens == NULL)
        {
            free(ha);
            return NULL;
        }
        ha->qtd = 0;
        for(i = 0; i < ha->TABLE_SIZE; i++)
            ha->itens[i] = NULL;    
    }
    return ha;
}

/*
 * liberaHash: libera toda a memória usada pela tabela hash.
 * Parâmetros:
 *  - ha: ponteiro para a tabela hash a ser liberada.
 * Observação: trata ponteiro NULL silenciosamente.
 */
void liberaHash(Hash* ha)
{
    if(ha != NULL)
    {
        int i;
        for(i = 0; i < ha->TABLE_SIZE; i++)
        {
            if(ha->itens[i] != NULL)
                free(ha->itens[i]);
        }
        free(ha->itens);
        free(ha);
    }
}

/*
 * chaveDivisao: função de dispersão (hash) por divisão.
 * Recebe uma chave inteira e aplica o método da divisão para
 * obter um índice no intervalo [0, TABLE_SIZE-1].
 */
int chaveDivisao(int chave, int TABLE_SIZE)
{
    return (chave & 0x7FFFFFFF) % TABLE_SIZE;
}

/*
 * chaveMultiplicacao: função de dispersão por multiplicação.
 * Usa uma constante A (fração irracional) para espalhar melhor as chaves.
 */
int chaveMultiplicacao(int chave, int TABLE_SIZE)
{
    float A = 0.6180339887;
    float val = chave * A;
    val = val - (int) val;
    return (int) (TABLE_SIZE * val);
}

/*
 * chaveDobra: função de dispersão por dobra (folding).
 * Divide a chave em partes, faz XOR e retorna um resultado inteiro.
 */
int chaveDobra(int chave, int TABLE_SIZE)
{
    int num_bits = 10;
    int parte1 = chave >> num_bits;
    int parte2 = chave & (TABLE_SIZE - 1);
    return (parte1 ^ parte2);
}

/*
 * valorString: converte uma string em um valor inteiro (hash básico)
 * multiplicando por uma constante e acumulando os caracteres.
 * Retorna um inteiro que pode ser usado como chave para funções hash.
 */
int valorString(char* str)
{
    int i, valor = 7;
    int tam = strlen(str);
    for(i = 0; i < tam; i++)
        valor = 31 * valor * (int) str[i];
    return valor;
}

/*
 * insereHash_SemColisao: insere um elemento assumindo que
 * não haverá colisões (a posição calculada estará vazia).
 * Parâmetros:
 *  - ha: tabela hash
 *  - al: registro do aluno a inserir
 * Retorno: 1 se inseriu com sucesso, 0 caso contrário.
 */
int insereHash_SemColisao(Hash* ha, struct aluno al)
{
    if(ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int chave = al.matricula;
    // int chave = valorString(al.nome);
    int pos = chaveDivisao(chave, ha->TABLE_SIZE);
    struct aluno* novo;
    novo = (struct aluno*) malloc(sizeof(struct aluno));
    if(novo == NULL)
        return 0;
    *novo = al;
    ha->itens[pos] = novo;
    ha->qtd++;
    return 1;
}

/*
 * buscaHash_SemColisao: busca um elemento assumindo ausência de colisões.
 * Parâmetros:
 *  - ha: tabela hash
 *  - mat: matrícula (chave) a buscar
 *  - al: ponteiro onde será copiado o registro encontrado
 * Retorno: 1 se encontrado, 0 caso contrário.
 */
int buscaHash_SemColisao(Hash* ha, int mat, struct aluno* al)
{
    if(ha == NULL)
        return 0;

    int pos = chaveDivisao(mat, ha->TABLE_SIZE);
    if(ha->itens[pos] == NULL)
        return 0;
    *al = *(ha->itens[pos]);
    return 1;
}

/*
 * sondagemLinear: função de resolução de colisões por sondagem linear.
 * Recebe a posição inicial e o número de tentativas i e retorna
 * a nova posição a ser testada.
 */
int sondagemLinear(int pos, int i, int TABLE_SIZE)
{
    return ((pos + i) & 0x7FFFFFFF) % TABLE_SIZE;
}

/*
 * sondagemQuadratica: resolução de colisões por sondagem quadrática.
 * Usa uma função quadrática de i para reduzir agrupamentos.
 */
int sondagemQuadratica(int pos, int i, int TABLE_SIZE)
{
    pos = pos + 2*i + 5*i*i;
    return (pos & 0x7FFFFFFF) % TABLE_SIZE;
}

/*
 * duploHash: implementação básica de double hashing.
 * H1 é a posição inicial; H2 é uma segunda função de hash.
 * Retorna a nova posição baseada em i (número de tentativas).
 */
int duploHash(int H1, int chave, int i, int TABLE_SIZE)
{
    int H2 = chaveDivisao(chave, TABLE_SIZE-1) + 1;
    return ((H1 + i*H2) & 0x7FFFFFFF) & TABLE_SIZE;
}

/*
 * insereHash_EnderAberto: insere usando endereçamento aberto
 * com sondagem linear (procura próxima posição livre).
 * Retorno: 1 se inseriu, 0 caso contrário.
 */
int insereHash_EnderAberto(Hash* ha, struct aluno al)
{
    if(ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int chave = al.matricula;
    int i, pos, newPos;
    pos = chaveDivisao(chave, ha->TABLE_SIZE);
    for(i = 0; i < ha->TABLE_SIZE; i++)
    {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if(ha->itens[newPos] == NULL)
        {
            struct aluno* novo;
            novo = (struct aluno*) malloc(sizeof(struct aluno));
            if(novo == NULL)
                return 0;
            *novo = al;
            ha->itens[newPos] = novo;
            ha->qtd++;
            return 1;
        }
    }
    return 0;
}

/*
 * buscaHash_EnderAberto: busca usando endereçamento aberto
 * com sondagem linear; percorre a sequência gerada até
 * encontrar a chave ou uma posição vazia.
 * Retorno: 1 se encontrado, 0 caso contrário.
 */
int buscaHash_EnderAberto(Hash* ha, int mat, struct aluno* al)
{
    if(ha == NULL)
        return 0;
    
    int i, pos, newPos;
    pos = chaveDivisao(mat, ha->TABLE_SIZE);
    for(i = 0; i < ha->TABLE_SIZE; i++)
    {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if(ha->itens[newPos] == NULL)
            return 0;
        if(ha->itens[newPos]->matricula == mat)
        {
            *al = *(ha->itens[newPos]);
            return 1;
        }
    }
    return 0;
}