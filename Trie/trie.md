# Trie (Árvore Prefixo)

Uma Trie (ou árvore de prefixos) é uma árvore onde cada aresta representa um caractere.
É usada para armazenar um conjunto de palavras de maneira eficiente para buscas por prefixo.

## Estrutura:
- Cada nó (`struct NO`) contém:
  - `char letra`: caractere associado ao nó.
  - `bool fimpalavra`: marca se o caminho até esse nó corresponde a uma palavra válida.
  - `struct NO* filhos[26]`: ponteiros para os 26 filhos (letras 'a' a 'z').
- A raiz é um nó especial (vazio) que inicia todas as palavras.

## Operações implementadas (em `trie.c`):
- `cria_NO` / `cria_Trie`: criação e inicialização da Trie.
- `insere_Trie`: insere uma palavra na Trie (somente letras A-Z / a-z).
- `consulta_Trie`: verifica se uma palavra existe na Trie.
- `remove_palavra`: remove uma palavra da Trie (libera nós inúteis).
- `libera_Trie`: libera toda a estrutura e memória associada.
- `estaVazia_Trie`: verifica se a Trie está vazia.
- `imprime_Trie`: imprime todas as palavras armazenadas.
- Funções auxiliares.

## Complexidades (média/teórica):
- Inserção: **O(L)**, onde **L** é o tamanho da palavra.
- Busca/Consulta: **O(L)**.
- Remoção: **O(L)** para localizar; pode liberar até **O(L)** nós.

## Observações:
- A implementação atual suporta apenas o alfabeto inglês básico (26 letras),
  e converte caracteres para minúsculos.
- Palavras contendo caracteres não-alfabéticos são rejeitadas pela validação.
---