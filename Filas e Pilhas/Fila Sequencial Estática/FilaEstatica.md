# Fila Sequencial Estática

Uma fila sequencial estática é uma implementação de fila (**FIFO** — First In, First Out) usando um vetor de tamanho fixo. Os elementos são enfileirados no **final** e desenfileirados no **inicio**. Para aproveitar o espaço do vetor quando elementos são removidos, costuma-se usar um buffer circular.

## Características principais
- Estrutura: vetor de tamanho fixo `MAX`, com indices `inicio`, `final` e contador `qtd`.
- Comportamento: o primeiro elemento inserido é o primeiro a ser removido (**FIFO**).
- Buffer circular: `final` e `inicio` são atualizados com `(indice + 1) % MAX` para circular no vetor.

## Operações e complexidade
- `cria_Fila()` — cria e inicializa a fila. **O(1)**
- `libera_Fila()` — libera a estrutura. **O(1)**
- `tamanho_Fila()` — retorna a quantidade de elementos. **O(1)**
- `Fila_cheia()` — verifica se a fila está cheia. **O(1)**
- `Fila_vazia()` — verifica se a fila está vazia. **O(1)**
- `insere_Fila()` — insere elemento no final (enqueue). **O(1)**
- `remove_Fila()` — remove elemento do início (dequeue). **O(1)**
- `consulta_Fila()` — consulta o elemento do início sem remover (peek). **O(1)**
- `imprime_Fila()` — imprime o elemento do início. **O(1)**

## Vantagens
- Simplicidade e baixo overhead de memória (além do vetor fixo).
- Operações em tempo constante.

## Limitações
- Capacidade fixa: não cresce dinamicamente; se `MAX` for pequeno, pode ficar cheia.
- Deve-se planejar `MAX` conforme uso previsto ou optar por fila dinâmica encadeada quando necessário crescer.

## Uso
- Adequada para cenários com número máximo conhecido de elementos ou onde a limitação de tamanho é aceitável.
---