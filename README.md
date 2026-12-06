# MiniPlayer — ICC002 (2026/2)
Projeto integrador progressivo, em duplas, em C. Reprodução **simulada**.

## Compilação e Execução

O projeto foi desenvolvido em C e compilado no Windows utilizando GCC e mingw32-make.

Para compilar o MiniPlayer:

`mingw32-make -B all`

Para executar:

`.\build\miniplayer.exe`

## Testes

Para executar o teste da M01:

`mingw32-make -B test`

Para executar os testes incrementais da M02, M03 e M04:

`mingw32-make -B test_missoes`

Todos os testes das missões M01 a M04 passaram no Windows, sem erros ou avisos na compilação.

## Contratos

- `void *carga` é genérico; a lista não conhece `t_musica`.
- A lista possui os nós, não as cargas, salvo quando `lse_destruir` recebe callback destruidor.
- As funções de remoção devolvem a carga e liberam apenas o nó.
- O tipo `t_elem` fica definido somente dentro de `lse.c`.
- As funções de busca e remoção utilizam callbacks para comparar as cargas.

## Como documentar
Preencher `docs/arquitetura.md`, `docs/contratos.md`, `docs/diario-de-bordo.md` e `docs/relatorio-testes.md` a cada missão. Ver `GUIA_ESTUDANTE.md`.


## Estado atual do projeto

### M01 - Memória e Música (11/11)

Foram implementadas as funções:

- `musica_criar()`: utiliza malloc para reservar memória,
  armazena os dados da música e retorna seu endereço.
- `musica_destruir()`: libera a memória alocada para a música.

Os campos de título e artista possuem 80 posições.
A cópia dos textos é limitada a 79 caracteres,
reservando a última posição para '\0'.

### Testes realizados

A compilação foi realizada no Windows utilizando GCC.

Comandos utilizados:

mingw32-make -B test

Resultado: test_musica: OK

Código de saída: 0

A M01 passou nos testes existentes.

### M02 - Lista Simplesmente Encadeada (13/11)

Na M02, implementamos as funções lse_criar, lse_tamanho, lse_primeiro e lse_destruir para trabalhar com uma lista vazia.

Também fizemos testes com listas independentes, consultas em listas vazias e ponteiros NULL.

Resultado: M02: teste de contrato passou.

### M03 - Encadeamento e Percurso (16/11)

Na M03, implementamos a inserção no início da lista e o percurso dos elementos usando callback.

Também atualizamos a função lse_destruir para liberar todos os nós e permitir a liberação das cargas por meio de um callback.

Testamos a ordem dos elementos, o tamanho da lista, o percurso e a destruição.

Resultado: M03: todos os testes passaram.

### M04 - Inserção no Fim, Busca e Remoção (18/11)

Na M04, implementamos as funções lse_inserir_fim, lse_buscar, lse_remover e lse_remover_inicio.

Agora podemos inserir elementos no final da lista, procurar uma carga e remover elementos do início, meio ou fim.

Testamos listas vazias, elementos repetidos, busca por chave, remoções e entradas inválidas.

Resultado: M04: todos os testes passaram.

### Como executar os testes até a M04

Os testes foram executados no Windows, utilizando GCC e mingw32-make.

Na pasta principal do projeto, usamos:

`mingw32-make -B test_missoes`

Esse comando executa os testes incrementais da M02, M03 e M04.

Os três testes passaram sem erros ou avisos na compilação.


