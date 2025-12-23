# Deque Estático (Fila Dupla)

Um deque (double-ended queue) é uma estrutura de dados que permite inserções e remoções em ambas as extremidades — início (frente) e final (traseira).

## Implementação deste diretório

- Tipo: Implementação estática (vetor de tamanho fixo)
- Arquivos:
  - `DequeEstatico.h` : definição da interface e constantes (ex.: `MAX`).
  - `DequeEstatico.c` : implementação das operações do deque.

## Operações suportadas

- `cria_Deque()` — cria e inicializa um deque.
- `libera_Deque(dq)` — libera a memória do deque.
- `tamanho_Deque(dq)` — retorna o número de elementos.
- `Deque_cheio(dq)` — verifica se o deque está cheio.
- `Deque_vazio(dq)` — verifica se o deque está vazio.
- `insereInicio_Deque(dq, al)` — insere um elemento na frente.
- `insereFinal_Deque(dq, al)` — insere um elemento na traseira.
- `removeInicio_Deque(dq)` — remove o elemento da frente.
- `removeFinal_Deque(dq)` — remove o elemento da traseira.
- `consultaInicio_Deque(dq, al)` — consulta (sem remover) o elemento da frente.
- `consultaFinal_Deque(dq, al)` — consulta (sem remover) o elemento da traseira.
- `imprime_Deque(dq)` — imprime todos os elementos do deque.

## Características

- Representação interna: buffer circular em um array estático de tamanho `MAX`.
- Complexidade (todas as operações principais): **O(1)** — índice ajustado modularmente.
- Limitação: capacidade fixa (`MAX`). Ao atingir `MAX`, novas inserções falham até que haja remoções.

## Observações
- Para uso em cenários sem limite de tamanho conhecido, prefira uma implementação dinâmica (lista encadeada) para evitar estouro por capacidade.
---