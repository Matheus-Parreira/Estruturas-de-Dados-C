typedef struct NO* Trie;

Trie* cria_Trie();
int insere_Trie(Trie* raiz, char* palavra);
int consulta_Trie(Trie* raiz, char* palavra);
int remove_palavra(Trie* raiz, char* palavra);
void libera_Trie(Trie* raiz);
void imprime_Trie(Trie *raiz);
void total_palavra(struct NO *atual, int *qtd);
int estaVazia_Trie(Trie *raiz);