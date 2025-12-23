# Lista Dinâmica Encadeada (Lista Ligada Simples)

Uma lista dinâmica encadeada é uma colecção de elementos (nós) onde cada nó contém os dados e um ponteiro para o próximo nó. Nesta implementação cada nó armazena uma estrutura `aluno` (com matrícula, nome e 3 notas).

## Características

- Estrutura: lista simplesmente encadeada (cada nó aponta apenas para o próximo).
- Alocação: dinâmica (usa `malloc`/`free`).
- Acesso: sequencial (não há acesso direto por índice sem percorrer a lista).

## Operações implementadas

- `cria_lista()` — cria e inicializa a lista.
- `libera_lista()` — libera todos os nós e o ponteiro da lista.
- `insere_lista_inicio()` — insere um elemento no início (**O(1)**).
- `insere_lista_final()` — insere no final (**O(n)** nesta implementação).
- `insere_lista_ordenada()` — insere mantendo a lista ordenada por matrícula (**O(n)**).
- `remove_lista()` — remove um elemento pela matrícula (**O(n)**).
- `remove_lista_inicio()` — remove o primeiro elemento (**O(1)**).
- `remove_lista_final()` — remove o último elemento (**O(n)**).
- `consulta_lista_pos()` — consulta por posição (**O(n)**).
- `consulta_lista_mat()` — consulta por matrícula (**O(n)**).
- `tamanho_lista()` — conta elementos (**O(n)**).
- `lista_cheia()` — sempre retorna 0 (para lista dinâmica).
- `lista_vazia()` — verifica se a lista está vazia (**O(1)**).
- `imprime_lista()` — imprime todos os elementos no console.

## Complexidades (tempo)

- Inserção no início: **O(1)**
- Inserção no fim (quando não há ponteiro para último): **O(n)**
- Remoção no início: **O(1)**
- Remoção/remoção por chave ou busca: **O(n)**
- Consulta por posição ou chave: **O(n)**

## Quando usar

- Quando precisar de inserções/remoções frequentes sem realocar todo o bloco de memória.
- Quando o acesso aleatório por índice não é necessário.

## Observações

- Para melhorar a eficiência na inserção no fim, pode-se manter um ponteiro para o último nó.
- Sempre liberar a lista com `libera_lista()` para evitar vazamento de memória.

---