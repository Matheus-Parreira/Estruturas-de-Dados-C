# Pilha Dinâmica

Uma pilha (stack) é uma estrutura de dados do tipo **LIFO** — Last In, First Out (último a entrar, primeiro a sair). Nesta implementação a pilha é dinâmica e é representada por uma lista ligada onde cada nó guarda os dados de um aluno (`struct aluno`) e um ponteiro para o próximo nó.

## Representação
- Cada nó (`Elem`) contém um `struct aluno dados` e um ponteiro `prox` para o próximo elemento.
- A pilha é representada por um ponteiro para o primeiro nó (topo). A estrutura `Pilha` é, na prática, um ponteiro para `Elem*`.

## Operações oferecidas (funções)
- `Pilha* cria_Pilha()` — cria e inicializa a pilha. (**O(1)**)
- `void libera_Pilha(Pilha* pi)` — libera todos os nós e a estrutura da pilha. (**O(n)**)
- `int consulta_topo_Pilha(Pilha* pi, struct aluno *al)` — copia os dados do elemento no topo para `al` sem removê-lo. Retorna 1 em sucesso, 0 em erro. (**O(1)**)
- `int insere_Pilha(Pilha* pi, struct aluno al)` — empilha um novo elemento no topo. Retorna 1 em sucesso, 0 em erro. (**O(1)**)
- `int remove_Pilha(Pilha* pi)` — desempilha o elemento do topo. Retorna 1 em sucesso, 0 em erro. (**O(1)**)
- `int tamanho_Pilha(Pilha* pi)` — retorna o número de elementos na pilha. (**O(n)**)
- `int Pilha_cheia(Pilha* pi)` — verifica se a pilha está cheia. Para pilha dinâmica sempre retorna 0 (não cheia).
- `int Pilha_vazia(Pilha* pi)` — verifica se a pilha está vazia. Retorna 1 se vazia/ inválida, 0 caso contrário. (**O(1)**)
- `void imprime_Pilha(Pilha* pi)` — imprime os elementos da pilha do topo até o fundo.

## Complexidade
- Operações de inserir, remover e consultar topo são **O(1)**.
- Liberação completa e cálculo de tamanho são **O(n)** no número de elementos.

## Notas de uso
- Como a pilha é dinâmica, a limitação prática é a memória disponível.
- `Pilha_cheia` retorna 0 nesta implementação porque não há limite fixo.
- Antes de usar, chame `cria_Pilha()` e ao terminar chame `libera_Pilha()` para evitar vazamentos de memória.
---

