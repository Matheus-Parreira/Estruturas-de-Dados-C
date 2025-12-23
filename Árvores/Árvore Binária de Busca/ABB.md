# Árvore Binária de Busca (ABB)
Uma Árvore Binária de Busca (ABB) é uma estrutura de dados em árvore na qual cada nó contém um valor e dois ponteiros (esquerda e direita). Para todo nó, os valores da subárvore esquerda são menores que o valor do nó e os valores da subárvore direita são maiores. Essa propriedade permite buscas, inserções e remoções eficientes em média.

## Operações implementadas nesta pasta
- Criação: `cria_ArvBin()` — aloca e inicializa a estrutura da árvore.
- Inserção: `insere_ArvBin()` — insere um valor mantendo a propriedade da ABB.
- Remoção: `remove_ArvBin()` — remove um valor (usa `remove_atual()` internamente).
- Consulta: `consulta_ArvBin()` — verifica se um valor está presente.
- Verificação vazia: `estaVazia_ArvBin()` — indica se a árvore está vazia.
- Liberação: `libera_ArvBin()` / `libera_NO()` — libera memória da árvore.
- Traversais: `preOrdem_ArvBin()`, `emOrdem_ArvBin()`, `posOrdem_ArvBin()` — percorrem e imprimem nós.
- Utilitários: `totalNO_ArvBin()` (conta nós) e `altura_ArvBin()` (calcula altura).

## Complexidade (média vs pior caso)
- Busca, Inserção, Remoção (média): **O(log n)**
- Busca, Inserção, Remoção (pior caso, árvore degenerada): **O(n)**
- Percursos (pre/ordem/pós): **O(n)**
- Espaço: **O(n)**

## Observações e boas práticas
- Para garantir desempenho balanceado (**O(log n)**), considere usar árvores auto-balanceadas (AVL, Red-Black) quando necessário.
- Cuide da verificação de retorno de `malloc` ao alocar nós.
---