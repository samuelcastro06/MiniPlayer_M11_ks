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

Para executar os testes incrementais da M02 até a M11 e o teste próprio da M11:

`mingw32-make -B test_missoes`

Todos os testes das missões M01 a M11 passaram no Windows, sem erros ou avisos na compilação.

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

### M05 - Inserção Ordenada (23/11)

Na M05, implementamos a função lse_inserir_ordenado utilizando um comparador genérico.

Testamos a inserção em listas vazias, no início, meio e fim, mantendo a ordem de chegada dos elementos com chaves iguais.

Resultado: M05: todos os testes passaram.

### M06 - Pilha (25/11)

Na M06, implementamos as funções pilha_criar, pilha_empilhar, pilha_desempilhar, pilha_topo e pilha_destruir utilizando a lista.

Testamos a ordem LIFO, a consulta ao topo sem remover, pilhas independentes, pilhas vazias e argumentos inválidos.

Resultado: M06: todos os testes passaram.

### M07 - Player (27/11)

Na M07, implementamos as funções player_criar, player_reproduzir, player_anterior, player_avancar, player_atual e player_destruir.

Utilizamos duas pilhas para guardar o histórico e o avanço das músicas. Testamos a reprodução, a navegação e a música atual.

Resultado: M07: todos os testes passaram.

### M08 - Fila (30/11)

Na M08, implementamos as funções fila_criar, fila_enfileirar, fila_desenfileirar, fila_frente e fila_destruir utilizando a lista.

Também acrescentamos o ponteiro fim na lista para realizar a inserção no final em O(1).

Testamos a ordem FIFO e as operações da lista após a alteração.

Resultado: M08: testes aprovados

### M09 - Integração da Fila com o Player (06/12)

Na M09, implementamos as funções player_enfileirar, player_proxima e player_proximo para utilizar a fila de músicas no player.

Testamos a ordem da fila, a consulta sem remover, a reprodução da próxima música e a navegação pelo histórico e avanço.

Resultado: M09: testes aprovados.

### M10 - Persistência da biblioteca (06/12)

Na M10, implementamos as funções biblioteca_salvar e biblioteca_carregar no módulo persistencia.

Salvamos o ID, título, artista e duração das músicas em um arquivo textual, mantendo a ordem e os elementos repetidos. O estado do player não é salvo.

Testamos listas vazias, arquivos inválidos, a validação dos campos e a recuperação das músicas. Também fizemos a demonstração em duas execuções, utilizando data/biblioteca.txt.

Resultado: M10: testes passaram

### Como executar os testes até a M10

Os testes foram executados no Windows, utilizando GCC e mingw32-make.

Na pasta principal do projeto, usamos:

`mingw32-make -B test test_missoes`

Esse comando executa os testes da M01 e os testes incrementais da M02 até a M10.

Para executar a demonstração da M10:

`mingw32-make demo_m10`

A demonstração salva e recupera as músicas em data/biblioteca.txt. O arquivo é sobrescrito, por isso deve conter apenas dados de demonstração.

Todos os testes passaram sem erros ou avisos na compilação.

### M11 - Integração e testes finais (07/12)

Na M11, integramos a biblioteca, o player e a persistência em um menu textual. Podemos cadastrar, listar e localizar músicas, reproduzir, enfileirar, consultar atual e próxima, voltar, avançar, salvar e carregar. Para IDs repetidos, informamos a ocorrência na ordem da biblioteca.

Testamos a navegação, a recuperação em duas execuções e a preservação da sessão ao carregar um arquivo inválido. O arquivo utilizado é data/biblioteca.txt. Ao carregar com sucesso, o player fica vazio.

Resultado: M11: integracao aprovada

Teste próprio: M11: teste proprio aprovado (sessao preservada)

Para executar os testes da M11:

`mingw32-make test_m11`

`mingw32-make test_m11_proprio`

No Linux, usamos `make test_m11_san` para verificar o teste oficial com ASan e UBSan. Não houve diagnósticos.
