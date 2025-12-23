# Deque Dinâmico

Um *deque* (double-ended queue) dinâmico é uma estrutura de dados que permite inserção e remoção de elementos nas duas extremidades — início e final — com custo **O(1)** em média quando implementado com listas duplamente encadeadas.

## Estrutura

Nesta implementação a estrutura principal é `Deque` (em `DequeDinamico.c` / `DequeDinamico.h`) composta por:

- `inicio` : ponteiro para o primeiro nó (ou NULL se vazio)
- `final` : ponteiro para o último nó (ou NULL se vazio)
- `qtd` : quantidade de elementos

Cada nó (`Elem`) guarda:

- `ant` : ponteiro para o nó anterior
- `dados` : uma struct `aluno` com campos como `matricula`, `nome`, `n1`, `n2`, `n3`
- `prox` : ponteiro para o próximo nó

## Operações fornecidas

- `cria_Deque()` — cria e retorna um novo deque vazio.
- `libera_Deque(Deque* dq)` — libera toda a memória associada ao deque.
- `tamanho_Deque(Deque* dq)` — retorna a quantidade de elementos.
- `Deque_vazio(Deque* dq)` — verifica se o deque está vazio.
- `Deque_cheio(Deque* dq)` — sempre retorna 0 (deque dinâmico não fica "cheio").
- `insereInicio_Deque(Deque* dq, struct aluno al)` — insere um elemento no início.
- `insereFinal_Deque(Deque* dq, struct aluno al)` — insere um elemento no final.
- `removeInicio_Deque(Deque* dq)` — remove o elemento do início.
- `removeFinal_Deque(Deque* dq)` — remove o elemento do final.
- `consultaInicio_Deque(Deque* dq, struct aluno *al)` — lê o elemento do início sem remover.
- `consultaFinal_Deque(Deque* dq, struct aluno *al)` — lê o elemento do final sem remover.
- `imprime_Deque(Deque* dq)` — imprime os dados de todos os elementos do deque.

## Complexidade

- Inserção no início/final: **O(1)**
- Remoção do início/final: **O(1)**
- Consulta início/final: **O(1)**
- Impressão de todos os elementos: **O(n)**
---