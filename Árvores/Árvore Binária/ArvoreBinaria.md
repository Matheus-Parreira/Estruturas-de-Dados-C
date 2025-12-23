# Árvore Binária

Uma árvore binária é uma estrutura de dados hierárquica em que cada nó tem, no máximo, dois filhos: esquerdo e direito.

## Representação

- Cada nó (`struct NO`) contém um inteiro `info` e ponteiros `esq` e `dir` para as subárvores.
- A raiz é representada por `ArvBin*`, que é um ponteiro para um ponteiro para `struct NO`.

## Operações implementadas

- `cria_ArvBin()` — cria e inicializa a raiz da árvore.
- `libera_NO(no)` — libera recursivamente os nós a partir de `no` (pós-ordem).
- `libera_ArvBin(raiz)` — libera toda a árvore e o ponteiro raiz.
- `insere_ArvBin(raiz, valor)` — insere um novo nó com `valor` (não permite duplicatas); não realiza balanceamento.
- `estaVazia_ArvBin(raiz)` — verifica se a árvore está vazia.
- `totalNO_ArvBin(raiz)` — retorna o total de nós na árvore.
- `altura_ArvBin(raiz)` — retorna a altura (número de níveis) da árvore.
- `preOrdem_ArvBin(raiz)` — percorre em pré-ordem (raiz, esquerda, direita) e imprime os valores.
- `emOrdem_ArvBin(raiz)` — percorre em ordem (esquerda, raiz, direita) e imprime os valores (em ABB, retorna ordenado).
- `posOrdem_ArvBin(raiz)` — percorre em pós-ordem (esquerda, direita, raiz) e imprime os valores.

## Complexidades (médias/aproximações)

- Inserção: **O(h)** onde h é a altura da árvore. Em pior caso (árvore degenerada) **O(n)**.
- Busca/percursos: **O(n)** para travessias que visitam todos os nós.
- Cálculo de altura/total de nós: **O(n)** (visita recursivamente todos os nós).

## Observações

- Esta implementação não é uma Árvore Binária de Busca balanceada — para uso em que buscas rápidas são críticas, prefira AVL ou Red-Black.
---