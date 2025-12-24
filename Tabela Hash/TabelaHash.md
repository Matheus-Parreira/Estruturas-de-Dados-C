# Tabela Hash
Uma tabela hash (ou tabela de dispersão) é uma estrutura de dados que associa chaves a valores
permitindo operações de inserção, busca e remoção (não implementada aqui) em tempo médio próximo de **O(1)**.

## Funções de hash incluídas

- `chaveDivisao`: método por divisão (retorna `chave % TABLE_SIZE`).
- `chaveMultiplicacao`: método por multiplicação (usa constante A ≈ 0.6180339).
- `chaveDobra`: método por dobra (folding), combina partes da chave.
- `valorString`: transforma uma `string` em um valor inteiro (útil para gerar chaves a partir de nomes).

## Estratégias de tratamento de colisões

Este repositório apresenta duas abordagens:

- Inserção sem tratamento de colisão (`insereHash_SemColisao`) — usada apenas quando se tem garantia
  de que não haverá colisões (exemplo educacional).
- Endereçamento aberto (endereçamento aberto com sondagem linear) — implementado em
  `insereHash_EnderAberto` e `buscaHash_EnderAberto`. Também existem funções auxiliares para sondagem
  quadrática (`sondagemQuadratica`) e dupla-hash (`duploHash`) para experimentar outras estratégias.

## Observações de uso

- A implementação aloca dinamicamente cópias de `struct aluno` ao inserir itens.
- Ao escolher `TABLE_SIZE`, preferir um número primo quando usar sondagem/duplo-hash para reduzir colisões.

## Complexidades

- Inserção/Busca (média): **O(1)**
- Inserção/Busca (pior caso): **O(n)** — quando há muitas colisões ou tabela quase cheia
---