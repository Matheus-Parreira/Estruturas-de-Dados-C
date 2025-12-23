# Árvore AVL

Uma Árvore AVL é uma árvore binária de busca balanceada onde, para todo nó,
o fator de balanceamento (diferença entre alturas das subárvores esquerda e direita)
é no máximo 1 em valor absoluto. Isso garante altura **O(log n)** e operações rápidas.

## Propriedades
- É uma árvore binária de busca (**BST**).
- Mantém balanceamento estrito via rotações (LL, RR, LR, RL).
- Complexidade: busca, inserção e remoção em **O(log n)** no pior caso.

## Operações nesta implementação
- `cria_ArvAVL()` : cria e inicializa a raiz da árvore.
- `libera_ArvAVL(raiz)` : desaloca toda a árvore.
- `insere_ArvAVL(raiz, valor)` : insere um valor mantendo o balanceamento.
- `remove_ArvAVL(raiz, valor)` : remove um valor mantendo o balanceamento.
- `consulta_ArvAVL(raiz, valor)` : busca por um valor, retorna 1 se encontrado.
- Percursos: `preOrdem_ArvAVL`, `emOrdem_ArvAVL`, `posOrdem_ArvAVL`.
- Funções auxiliares: `altura_NO`, `fatorBalanceamento_NO`, `procuraMenor`, etc.
---