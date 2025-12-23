# Lista Dinâmica Encadeada Circular

## Descrição
Uma lista dinâmica encadeada circular é uma estrutura onde cada nó aponta para o próximo, e o último nó aponta de volta para o primeiro, formando um ciclo. Nesse modelo não há um índice fixo; o controle da lista é feito por um ponteiro que referencia um nó (frequentemente o primeiro).

## Características
- Estrutura dinâmica: os nós são alocados e liberados em tempo de execução.
- Encadeada: cada nó contém um ponteiro para o próximo nó.
- Circular: o último nó aponta para o primeiro, permitindo iteração circular.
- Útil para filas circulares, buffers e algoritmos que precisem percorrer repetidamente a lista.

## Operações implementadas
- Criação e liberação: `cria_lista`, `libera_lista`.
- Consulta: `tamanho_lista`, `lista_vazia`, `lista_cheia` (sempre 0 para dinâmicas).
- Inserção: `insere_lista_inicio`, `insere_lista_final`, `insere_lista_ordenada`.
- Remoção: `remove_lista_inicio`, `remove_lista_final`, `remove_lista` (por matrícula).
- Busca: `busca_lista_pos` (por posição) e `busca_lista_mat` (por matrícula).
- Impressão: `imprime_lista` — exibe os dados armazenados.

## Complexidade
- Inserção no início: **O(1)** (exceto para ajustes finais que percorrem a lista) ou **O(n)** dependendo da implementação.
- Inserção no fim: **O(n)** — percorre para encontrar o último.
- Inserção ordenada: **O(n)**.
- Remoção (início/fim/por valor): **O(n)** no pior caso.
- Busca por posição ou por valor: **O(n)**.

## Observações
- A lista é representada por um ponteiro para `Elem*` (uma `Lista`), onde `*li` aponta para um nó da lista (frequentemente o primeiro).
- Em operações que precisam do último nó, o código percorre até encontrar o nó cuja `prox` aponta para o nó inicial.
- A função `lista_cheia` retorna sempre 0 porque a lista é alocada dinamicamente (limitada somente pela memória disponível).
---