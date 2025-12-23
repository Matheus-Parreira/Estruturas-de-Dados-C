# Lista Dinâmica Duplamente Encadeada

## Visão geral
Uma lista duplamente encadeada é uma coleção de nós onde cada nó possui ponteiros para o nó anterior (`ant`) e para o próximo nó (`prox`). Essa estrutura permite inserções e remoções eficientes no início e no fim, bem como remoções em posições intermediárias quando se tem o ponteiro para o nó.

## Estrutura do nó (nesta implementação)
Cada nó (`Elem`) contém:
- `ant`: ponteiro para o nó anterior
- `dados`: uma `struct aluno` com campos como `matricula`, `nome`, `n1`, `n2`, `n3`
- `prox`: ponteiro para o próximo nó

A lista é representada por um ponteiro para o primeiro nó (`Lista *`), onde um ponteiro nulo ou `*li == NULL` indica lista vazia.

## Operações suportadas
- `cria_lista()` — cria e inicializa a lista.
- `libera_lista()` — libera todos os nós e a estrutura da lista.
- `insere_lista_inicio()` — insere um elemento no início (**O(1)**).
- `insere_lista_final()` — insere um elemento no final (**O(n)** sem ponteiro para o fim).
- `insere_lista_ordenada()` — insere mantendo ordenação por matrícula (**O(n)**).
- `remove_lista()` — remove pelo valor da matrícula (**O(n)**).
- `remove_lista_inicio()` — remove o primeiro nó (**O(1)**).
- `remove_lista_final()` — remove o último nó (**O(n)**).
- `consulta_lista_pos()` — consulta por posição (**O(n)**).
- `consulta_lista_mat()` — consulta por matrícula (**O(n)**).
- `tamanho_lista()` — conta elementos (**O(n)**).
- `lista_vazia()` — verifica se está vazia (**O(1)**).
- `lista_cheia()` — sempre retorna 0 (lista dinâmica não tem limite fixo).
- `imprime_lista()` — imprime os dados dos alunos em cada nó.

## Complexidade
- Inserção no início: **O(1)**
- Inserção no fim: **O(n)** (na ausência de ponteiro para o último)
- Remoções e buscas: **O(n)** no pior caso

## Observações e sugestões
- Para acelerar inserções no fim, pode-se manter um ponteiro para o último nó (tail).
- A função `lista_cheia()` retorna sempre 0 porque a lista é dinâmica; a única limitação prática é a memória disponível.
---