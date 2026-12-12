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


Também executamos os testes no Windows utilizando GCC e mingw32-make. Antes dos ajustes nos Makefiles, o comando mkdir -p build apresentou erro no Windows. Ajustamos os comandos de criação de pasta e execução dos testes para funcionar nos dois sistemas.

Comandos utilizados após os ajustes:

- `mingw32-make test_m09` — `M09: testes aprovados.`
- `mingw32-make -B test test_missoes`
- `mingw32-make demo_m09`

Resultados da regressão no Windows:

- M01: test_musica: OK
- M02: teste de contrato passou.
- M03: todos os testes passaram.
- M04: todos os testes passaram.
- M05: todos os testes passaram.
- M06: todos os testes passaram.
- M07: todos os testes passaram.
- M08: testes aprovados
- M09: testes aprovados.

Resultado da demonstração no Windows:

```text
Reproduzir: A
Frente: B
Proximo: B
Anterior: A; fila: C
Proximo: C
Avanco e fila vazios.
```

Todos os testes passaram, sem erros ou avisos na compilação. A demonstração apresentou o mesmo resultado esperado no Linux.

## M10

Antes da implementação executamos `make test_m10` e obtivemos:

```
make: *** No rule to make target 'src/persistencia.c', needed by 'build/test_m10_incremental'. Stop.
```

Depois da implementação executamos `make -B test test_missoes demo_m10` e `make test_m10` no Linux.

- Lista vazia, ida e volta com duplicatas, ordem e campos: aprovados.
- LF, CRLF e última linha sem quebra: aprovados.
- Arquivo inexistente, argumentos inválidos, campos ausentes ou extras, números inválidos, linha longa e NUL: aprovados.
- Registro inválido não trunca arquivo existente: aprovado.
- Teste próprio teste_limites: id negativo, sinal positivo, título de 79 bytes e rejeição de espaço no número: aprovado.
- Regressão M01 até M09: todos passaram.
- Resultado M10: `M10: testes passaram`.

Demonstração em duas execuções (`demo_m10 salvar` e `demo_m10 carregar`):

```
1;Aquarela;Toquinho;240
2;Asa Branca;Luiz Gonzaga;180
Biblioteca salva.
```

As duas execuções apresentaram a mesma saída. Não houve erros ou avisos na compilação final. Não injetamos falhas de alocação ou escrita tardia; conferimos os caminhos de limpeza pela leitura do código.


### Testes no Windows

Executamos os comandos:

- `mingw32-make test_m10`
- `mingw32-make -B test test_missoes`
- `mingw32-make demo_m10`

Resultados da regressão no Windows:

- M01: test_musica: OK
- M02: teste de contrato passou.
- M03: todos os testes passaram.
- M04: todos os testes passaram.
- M05: todos os testes passaram.
- M06: todos os testes passaram.
- M07: todos os testes passaram.
- M08: testes aprovados
- M09: testes aprovados.
- M10: testes passaram

Resultado da demonstração no Windows:

```text
.\build\demo_m10.exe salvar
1;Aquarela;Toquinho;240
2;Asa Branca;Luiz Gonzaga;180
Biblioteca salva.
.\build\demo_m10.exe carregar
1;Aquarela;Toquinho;240
2;Asa Branca;Luiz Gonzaga;180
Biblioteca salva.
```

Todos os testes passaram sem erros ou avisos na compilação. As duas execuções mostraram os mesmos campos e a mesma ordem. A demonstração também salva novamente após carregar, por isso a mensagem final é a mesma.

## M11

Dupla: Kauã e Samuel. Ambiente: Windows (PowerShell, GCC e mingw32-make) e Linux (GCC e make). Commit: a registrar pela dupla.

### Diagnóstico e regressão

Antes da integração, mingw32-make, mingw32-make test e mingw32-make test_missoes passaram no Windows. Após a integração:

| Caso/comando | Esperado | Obtido | Status |
|---|---|---|---|
| mingw32-make -B | Compilar aplicação | Sem erros ou avisos | Aprovado |
| mingw32-make test | Aprovação M01 | test_musica: OK | Aprovado |
| mingw32-make test_missoes | Regressão M02–M11 e teste próprio | Todos passaram | Aprovado |
| mingw32-make test_m11 | Integração aprovada | M11: integracao aprovada | Aprovado |
| mingw32-make test_m11_proprio | Sessão preservada | M11: teste proprio aprovado (sessao preservada) | Aprovado |
| make test_m11_san (Linux) | Sem diagnósticos | M11: integracao aprovada; sem diagnósticos | Aprovado |

### Cenário manual no Windows

| Caso | Esperado | Obtido | Status |
|---|---|---|---|
| Cadastro e listagem | A, B, C | A, B, C | Aprovado |
| Reproduzir A; enfileirar B e C | Atual A; fila B,C | A; duas inserções confirmadas | Aprovado |
| Próximo | B | B | Aprovado |
| Anterior | A | A | Aprovado |
| Avançar | B | B | Aprovado |
| Anterior; próximo | A; C | A; C | Aprovado |
| Avançar | Falhar | Nao foi possivel avancar. | Aprovado |
| Consultar atual e próxima | C; fila vazia | C; Nenhuma musica. | Aprovado |

### Persistência em duas execuções no Windows

Primeira execução: cadastramos A, B e C, reproduzimos A, enfileiramos B e C, consumimos B, salvamos e saímos. Saída: `Biblioteca salva.`

Segunda execução: a biblioteca começou vazia. Após a opção 12, obtivemos `Biblioteca carregada. Player vazio.` A listagem mostrou os mesmos campos e ordem. Atual e próxima retornaram `Nenhuma musica.`; anterior, avanço e próximo foram recusados.

```
Get-Content .\data\biblioteca.txt
1;A;Artista A;180
2;B;Artista B;200
3;C;Artista C;240
```

### Teste próprio

O teste executa o menu em build/m11_proprio, com arquivo contendo um registro válido seguido de linha inválida. Confere a recusa do carregamento, atual A, próxima B, consumo de B, próxima C e listagem A,B,C. Passou no Windows e no Linux. Os arquivos temporários do teste são removidos ao final. O cenário manual de arquivo inválido também foi aprovado no Windows após a revisão de estilo.

### Sanitizadores

Execução confirmada no Linux:

```
make test_m11_san
ASAN_OPTIONS=detect_leaks=1 ./build/test_m11_san
M11: integracao aprovada
```

Compilação com -fsanitize=address,undefined e -fno-omit-frame-pointer. Não houve diagnósticos nos caminhos executados pelo teste oficial. Isso não prova ausência de todos os defeitos nem cobre todo o menu.

### Defeitos e correções

A aplicação inicial não ligava todos os módulos; corrigimos o Makefile. A consulta ao arquivo na raiz falhou no PowerShell; corrigimos o comando para data/biblioteca.txt. Não foi necessário alterar os TADs anteriores.

### Limitações e pendências

Reprodução simulada, sem exclusão de músicas e sem persistência da sessão do player. Falhas de alocação e escrita tardia não foram injetadas. Ensaio e commit final a realizar.

### Validação final da versão revisada (07/12)

No Windows, `mingw32-make -B`, `mingw32-make test` e `mingw32-make test_missoes` passaram sem erros ou avisos. O teste da M01, a regressão M02–M11 e o teste próprio foram aprovados.

| Caso manual | Esperado | Obtido | Status |
|---|---|---|---|
| Carregar arquivo inválido (12) | Recusar sem perder sessão | Falha ao carregar. Sessao mantida. | Aprovado |
| Consultar atual (5) | A | A | Aprovado |
| Consultar próxima (7) | B | B | Aprovado |
| Próximo (8) | B | B | Aprovado |
| Consultar próxima (7) | C | C | Aprovado |
| Listar (2) | A, B, C | A, B, C com campos originais | Aprovado |
| Salvar (11) e sair (0) | Sucesso | Biblioteca salva; retorno ao PowerShell | Aprovado |

Reexecutamos `make test_m11_san` no Linux, com código de saída 0:

```text
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined -fno-omit-frame-pointer missoes/M11/test_m11.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c  -o build/test_m11_san
ASAN_OPTIONS=detect_leaks=1 ./build/test_m11_san
M11: integracao aprovada
```

### Roteiro de demonstração M12

1. Explicar a arquitetura e a propriedade das músicas.
2. Cadastrar A, B e C; reproduzir A; enfileirar B e C; próximo, anterior, consultar próxima, avançar, anterior, próximo e avanço inválido.
3. Salvar, sair, abrir novamente e carregar; conferir campos, ordem e player vazio.
4. Mostrar teste oficial, teste próprio, regressão e evidência dos sanitizadores.
5. Explicar a troca segura da biblioteca e a ordem de destruição.
