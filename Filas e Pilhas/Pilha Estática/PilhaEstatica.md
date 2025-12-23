# Pilha Estática

Uma pilha (stack) é uma estrutura de dados do tipo **LIFO** (Last In, First Out — último a entrar, primeiro a sair). A `Pilha Estática` implementada nesta pasta usa um array de tamanho fixo (`MAX`) para armazenar os elementos, e um inteiro `qtd` para controlar a quantidade de elementos presentes.

## Operações fornecidas

- `cria_Pilha()` : cria e inicializa a pilha (aloca dinâmica, `qtd = 0`).
- `libera_Pilha(pi)` : libera a memória usada pela pilha.
- `insere_Pilha(pi, al)` : empilha um elemento no topo — retorna 1 em sucesso, 0 em falha (pilha cheia ou ponteiro NULL).
- `remove_Pilha(pi)` : desempilha (remove o elemento do topo) — retorna 1 em sucesso, 0 em falha (pilha vazia ou ponteiro NULL).
- `consulta_topo_Pilha(pi, al)` : consulta o elemento do topo sem removê-lo — retorna 1 em sucesso, 0 caso contrário.
- `tamanho_Pilha(pi)` : retorna o número de elementos (ou -1 se `pi` for NULL).
- `Pilha_cheia(pi)` : retorna 1 se cheia, 0 se não, -1 se `pi` for NULL.
- `Pilha_vazia(pi)` : retorna 1 se vazia, 0 se não, -1 se `pi` for NULL.
- `imprime_Pilha(pi)` : imprime os elementos da pilha do topo para a base.

## Complexidade

- Inserção (push): **O(1)**
- Remoção (pop): **O(1)**
- Consulta do topo: **O(1)**
- Impressão de todos os elementos: **O(n)**

## Características e quando usar

- Uso de memória: espaço fixo (estático). Vantagem: alocação simples e acesso rápido. Desvantagem: tamanho limitado por `MAX`.
- Use pilha estática quando o número máximo de elementos é conhecido e limitado, ou quando se deseja simplicidade e eficiência sem overhead de alocação por nó.
- Para casos onde o tamanho pode variar muito ou não é conhecido, prefira uma pilha dinâmica (encadeada).
---