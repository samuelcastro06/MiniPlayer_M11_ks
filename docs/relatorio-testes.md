# Relatório de testes

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar | Música com dados válidos | Criar a música e armazenar os dados corretamente | test_musica: OK | Aprovado |
| T02 | M01 | musica_destruir | Música criada no teste | Executar a liberação sem falhar | Teste terminou com código 0 | Aprovado |
| T03 | M02 | lse_criar (antes da implementação) | `lse.c` original do kit (stubs), teste `TESTE_INCREMENTAL_M02.c` | Teste falhar | `teste_lista_vazia: Assertion `l != NULL && "lse_criar deve retornar uma lista valida"' failed.` | Falha esperada |
| T04 | M02 | lse_criar, lse_tamanho, lse_primeiro, lse_destruir | Lista recém-criada, consultada e destruída (`teste_lista_vazia`) | Teste passar: lista não NULL, tamanho 0, primeiro NULL, destruição sem falha | `M02: teste de contrato passou.` | Aprovado |
| T05 | M02 | lse_criar, lse_destruir | Criação de duas listas independentes e destruição de uma delas (`teste_listas_independentes`) | Listas com endereços distintos e destruição de `a` não afeta `b` | `ok teste_listas_independentes` | Aprovado |
| T06 | M02 | lse_tamanho, lse_primeiro | Consultas repetidas em lista vazia (`teste_tamanho_nao_altera`, `teste_primeiro_nao_altera`) | Retornar 0 e NULL sem modificar a estrutura | `ok teste_tamanho_nao_altera` / `ok teste_primeiro_nao_altera` | Aprovado |
| T07 | M02 | lse_tamanho, lse_primeiro, lse_destruir | Passagem de ponteiro `NULL` (`teste_lista_nula`) | Retornar 0, NULL e encerrar sem falha de segmentação | `ok teste_lista_nula` | Aprovado |
| T08 | M02 | lse_criar, lse_destruir | 1000 ciclos consecutivos de criação e destruição (`teste_criar_destruir_repetido`) | Executar os 1000 ciclos sem travar ou apresentar falhas | `ok teste_criar_destruir_repetido` | Aprovado |


## Casos-limite
- Estrutura vazia: Testada na M02 e na M03.
- Estrutura com um elemento: Testada na M04.
- Chave inexistente: Testada na M04.
- Falha de alocação: Ainda não foi simulada.

## Memória

Compilamos utilizando GCC no Windows.

Comando utilizado:

`mingw32-make -B test`

Resultado: `test_musica: OK`

Código de saída: 0.

Na implementação, utilizamos malloc para reservar memória e free para liberar. Também utilizamos strncpy para limitar o tamanho dos textos.

Ainda não utilizamos ferramentas para verificar vazamentos de memória.

## M02

Compilamos utilizando GCC no Linux, com o Makefile fornecido pelo professor.

Comando de compilação:

`cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M02/TESTE_INCREMENTAL_M02.c src/lse.c -o build/m02_incremental`

Comando para executar:

`make -f missoes/M02/Makefile.incremental test_m02`

Resultado antes da implementação: teste_lista_vazia: Assertion `l != NULL && "lse_criar deve retornar uma lista valida"' failed.

Resultado após implementação:   ok  teste_lista_vazia
  ok  teste_listas_independentes
  ok  teste_tamanho_nao_altera
  ok  teste_primeiro_nao_altera
  ok  teste_lista_nula
  ok  teste_criar_destruir_repetido
M02: teste de contrato passou.


Na implementação, utilizamos malloc em `lse_criar` para reservar a memória da lista e free em `lse_destruir` para liberá-la.

Verificação de memória: ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)

## M03

Na M03, foram feitos testes para verificar a inserção de elementos no início da lista, a ordem dos elementos, o percurso da lista e a destruição com callback.

Os testes foram feitos no Windows, utilizando GCC e o Makefile principal integrado às missões.

Comando utilizado:

`mingw32-make test_missoes`

Também executamos a M03 separadamente usando o comando `mingw32-make -f missoes/M03/Makefile.incremental test_m03`.

O resultado foi `M03: todos os testes passaram.`, sem erros na compilação.

Resultados:

- T09: Lista vazia, verificando se o percurso não chama o callback. Aprovado.
- T10: Inserção de um elemento no início da lista, verificando o tamanho, o primeiro elemento e se o percurso faz uma visita. Depois, inserção de mais dois elementos, verificando o tamanho, o primeiro elemento e a ordem do percurso. Aprovado.
- T11: Inserção de cargas de tipos diferentes (`int` e `char`). Aprovado.
- T12: Destruição de uma lista com dois elementos alocados dinamicamente, verificando se o callback foi chamado duas vezes. Aprovado.
- T13: Testes com ponteiros NULL, verificando o comportamento das funções. Aprovado.

Resultado da execução:

`M02: teste de contrato passou.`

`M03: todos os testes passaram.`

A compilação terminou sem erros e sem avisos do GCC.

Foi necessário adaptar o comando de criação da pasta `build` nos Makefiles incrementais para funcionar no Windows.

Ainda não utilizamos uma ferramenta específica para verificar vazamentos de memória na M03.


## M04

Na M04, fizemos testes para verificar a inserção no final da lista, a busca por chave e a remoção dos elementos.

Os testes foram executados no Windows, utilizando GCC e o Makefile principal do projeto.

Comando utilizado:

`mingw32-make -B test_missoes`

Resultados:

- T14: Inserção de três elementos no final da lista, verificando a ordem e o tamanho. Aprovado.
- T15: Busca de elementos existentes e de uma chave inexistente, verificando se a lista continua igual. Aprovado.
- T16: Remoção de elementos no meio, no final e no início da lista, verificando o tamanho e a ordem após cada remoção. Aprovado.
- T17: Remoção com valores repetidos, verificando se apenas a primeira ocorrência é removida. Aprovado.
- T18: Remoção no início de uma lista vazia e de uma lista com um único elemento. Aprovado.
- T19: Busca e remoção utilizando uma estrutura de música e um comparador pelo ID. Aprovado.
- T20: Testes com lista NULL, comparador NULL e chave inexistente. Aprovado.
- T21: Reinserção de elementos após esvaziar a lista. Aprovado.

Resultado da execução:

`M02: teste de contrato passou.`

`M03: todos os testes passaram.`

`M04: todos os testes passaram.`

A compilação terminou sem erros e sem avisos do GCC.

Durante os testes, tivemos uma falha porque o vetor esperados não foi atualizado depois de reinserir um elemento. Corrigimos o teste e executamos novamente, com todos os resultados aprovados.

Não utilizamos uma ferramenta específica para verificar vazamentos de memória na M04.

## M05

Na M05, fizemos testes para verificar a inserção ordenada com comparador genérico, incluindo lista vazia, inserções no início, meio e fim, estabilidade dos elementos com chaves iguais e tratamento de argumentos inválidos.

Os testes foram executados no Windows, utilizando GCC.

Comando utilizado:

`mingw32-make test_m05`

Resultados:

- T22: Inserção em lista vazia, no início, no meio e no fim, verificando o tamanho e a ordem dos elementos. Aprovado.
- T23: Inserção de músicas com chaves iguais e diferentes, verificando se os empates mantêm a ordem de chegada. Aprovado.
- T24: Testes com lista NULL e comparador NULL, verificando se a lista permanece inalterada após as falhas e permite uma inserção válida posteriormente. Aprovado.

Resultado da execução:

`M05: todos os testes passaram.`

Também executamos separadamente os testes de regressão:

- `mingw32-make -f missoes/M03/Makefile.incremental test_m03` — `M03: todos os testes passaram.`
- `mingw32-make -f missoes/M04/Makefile.incremental test_m04` — `M04: todos os testes passaram.`

Por fim, executamos `mingw32-make test`, que retornou `test_musica: OK`.




## M06

Na M06, fizemos testes para verificar a pilha LIFO construída por composição com a lista, incluindo o topo sem remoção, a propriedade das cargas, as pilhas independentes, os argumentos inválidos e a intercalação de operações.

Os testes foram executados no Linux, utilizando GCC e o Makefile principal do projeto.

Comando utilizado:

`make -B test_missoes`

Resultados:

- T25: Ordem LIFO, topo sem remover, pilha vazia e reaproveitamento da pilha (lifo). Aprovado.
- T26: Duas pilhas independentes (independentes). Aprovado.
- T27: Destruição com callback e desempilhar transferindo a propriedade da carga (propriedade). Aprovado.
- T28: Pilha NULL em empilhar, topo, desempilhar e destruir (invalidos). Aprovado.
- T29: Intercalação de empilhar, topo e desempilhar, verificando a ordem de saída restante e o reaproveitamento da pilha depois de esvaziada (teste_intercalacao). Aprovado.

Resultado da execução:

M02: teste de contrato passou.

M03: todos os testes passaram.

M04: todos os testes passaram.

M05: todos os testes passaram.

M06: todos os testes passaram.

A compilação terminou sem erros e sem avisos do GCC.

Não simulamos falha de alocação em pilha_criar. A conferência de que a pilha já alocada é liberada quando a lista falha foi feita por revisão do código.



## M07

Na M07, implementamos o player para controlar a navegação entre músicas utilizando duas pilhas independentes. O player mantém a música atual, o histórico e o avanço.

Os testes foram executados no Windows utilizando GCC, com os parâmetros -std=c11 -Wall -Wextra -Wpedantic.

Comando utilizado para compilar:

`gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M07/test_m07.c src/player.c src/pilha.c src/lse.c -o build/test_m07_incremental.exe`

Comando utilizado para executar:

`.\build\test_m07_incremental.exe`

Resultado: `M07: todos os testes passaram.`

Também executamos a regressão manual das missões M02 até M08, compilando e executando os testes individualmente.

Resultados:

- M02: teste de contrato passou.
- M03: todos os testes passaram.
- M04: todos os testes passaram.
- M05: todos os testes passaram.
- M06: todos os testes passaram.
- M07: todos os testes passaram.
- M08: testes aprovados.

A análise do código confirmou que as operações de navegação preservam o estado anterior caso o empilhamento falhe. Essa situação não foi simulada automaticamente.

Resultado geral: todas as sete missões testadas foram aprovadas.

## M08

Na M08, fizemos testes para verificar a fila genérica FIFO construída por composição com a lista (src/fila.c) e a otimização da inserção no final da lista com o ponteiro fim (src/lse.c), garantindo a preservação dos invariantes em operações mistas.

Os testes foram executados no Linux, utilizando GCC e o Makefile principal do projeto.

Comando utilizado: make test_m08

Resultado antes da implementação de src/fila.c: test_m08_incremental: missoes/M08/test_m08.c:21: fifo: Assertion 'f&&g' failed.

Resultados após a implementação da fila e a otimização do ponteiro fim na LSE: `M08: testes aprovados`

Na execução de regressão (make test_missoes), os testes das missões anteriores e da M08 passaram.
## M09

Executamos make -B test_m09 antes da implementação. A compilação falhou pela falta das declarações das novas funções.

Após a implementação, executamos make -B test_m09 e make -B test test_missoes all no Linux com GCC (-std=c11 -Wall -Wextra -Wpedantic).

- integracao: FIFO, consulta sem retirar, anterior e avançar independentes da fila, limpeza do avanço e preservação das músicas. Aprovado.
- limites: NULL, fila vazia, duplicatas, primeira reprodução, seleção direta e players independentes. Aprovado.
- Regressão: test_musica: OK; M02, M03, M04, M05, M06, M07, M08 e M09 aprovadas. Compilação final sem erros ou avisos.
- Demonstração: make demo_m09, com biblioteca LSE proprietária das músicas. Resultado: Reproduzir A, frente B, próximo B, anterior A (fila C), próximo C, avanço e fila vazios.

Não simulamos falha de alocação. Pela revisão do código, player_reproduzir retorna antes de alterar o estado se pilha_empilhar falhar, e player_proximo só desenfileira após sucesso. A criação libera as pilhas se a fila falhar.
