# Lista Sequencial Estática

Uma *lista sequencial estática* é uma estrutura de dados baseada em um array com capacidade fixa (definida por `MAX`). Ela armazena elementos contiguamente na memória e mantém um contador `qtd` com o número atual de elementos.

## Representação

- A lista utiliza um array `dados[MAX]` para manter os elementos (no código, `struct aluno`).
- `qtd` indica quantos elementos estão ocupados — índices válidos vão de `0` a `qtd - 1`.

## Operações principais

- Criação e destruição:
  - `cria_lista()`: aloca e inicializa a lista (vazia).
  - `libera_lista(li)`: libera a memória alocada.

- Consulta:
  - `consulta_lista_pos(li, pos, &al)`: obtém elemento pela posição.
  - `consulta_lista_mat(li, mat, &al)`: busca elemento pela matrícula.

- Inserção:
  - `insere_lista_final(li, al)`: insere no final — **O(1)**.
  - `insere_lista_inicio(li, al)`: insere no início — **O(n)**.
  - `insere_lista_ordenada(li, al)`: insere mantendo ordenação por matrícula — **O(n)**.

- Remoção:
  - `remove_lista(li, mat)`: remove mantendo ordem (desloca à esquerda) — **O(n)**.
  - `remove_lista_otimizado(li, mat)`: remove sem manter ordem (substitui pelo último) — **O(1)** após localização.
  - `remove_lista_inicio(li)`: remove o primeiro elemento — **O(n)**.
  - `remove_lista_final(li)`: remove o último elemento — **O(1)**.

- Utilitários:
  - `tamanho_lista(li)`: retorna número de elementos.
  - `lista_cheia(li)`: verifica se `qtd == MAX`.
  - `lista_vazia(li)`: verifica se `qtd == 0`.
  - `imprime_lista(li)`: imprime todos os elementos.

## Vantagens

- Acesso por índice é rápido (**O(1)**).
- Simplicidade de implementação.

## Desvantagens

- Capacidade fixa: `MAX` limita o número de elementos.
- Inserções/remoções no meio ou início exigem deslocamentos (**O(n)**).

## Quando usar

- Quando o número máximo de elementos é conhecido e pequeno/limitado.
- Quando buscas por índice e iterações rápidas são importantes.
---