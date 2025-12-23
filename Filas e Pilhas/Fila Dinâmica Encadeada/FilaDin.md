# Fila Dinâmica Encadeada
Uma fila é uma estrutura de dados do tipo **FIFO** (First In, First Out):
- Elementos são inseridos no final da fila.
- Elementos são removidos do início da fila.

A implementação nesta pasta usa nós alocados dinamicamente, cada um contendo um registro `aluno` e um ponteiro para o próximo nó. A fila mantém ponteiros para o `inicio` e o `final`, além de um contador de quantidade (`qtd`).

## Operações principais (funções disponíveis)

- `cria_Fila()` — cria e inicializa uma fila vazia.
- `libera_Fila(Fila* fi)` — libera a fila e todos os seus nós.
- `tamanho_Fila(Fila* fi)` — retorna o número atual de elementos.
- `Fila_vazia(Fila* fi)` — verifica se a fila está vazia.
- `insere_Fila(Fila* fi, struct aluno al)` — insere um elemento no final da fila.
- `remove_Fila(Fila* fi)` — remove o elemento do início da fila.
- `consulta_Fila(Fila* fi, struct aluno *al)` — copia o elemento do início sem removê-lo.
- `imprime_Fila(Fila* fi)` — imprime os dados do elemento no início (útil para debug).

## Complexidades

- Inserção (insere_Fila): **O(1)**
- Remoção (remove_Fila): **O(1)**
- Consulta do início (consulta_Fila): **O(1)**
- Tamanho (`tamanho_Fila`): **O(1)**
---