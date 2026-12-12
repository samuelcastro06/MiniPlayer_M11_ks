# Diário de bordo

## Missão M01 — 11/11

- Integrantes e papéis: [Programou : Kauã Revisou : Kauã]
- Objetivo: Criar e destruir músicas utilizando memória dinâmica.
- O que implementamos: As funções musica_criar e musica_destruir, utilizando malloc para reservar memória e free para liberar.
- Decisão técnica e justificativa: Utilizamos strncpy para limitar a cópia dos títulos e artistas a 79 caracteres, deixando uma posição para '\0'.
- Problema encontrado e solução: Tivemos erros na utilização de strcpy. Corrigimos usando strncpy e adicionamos uma verificação para saber se malloc conseguiu reservar memória.
- Evidências de testes: Compilamos com GCC e executamos test_musica. O resultado foi test_musica: OK, com código de saída 0.
- Próxima ação: Continuar para a M02, trabalhando com os TADs e seus contratos.
Duplicar esta seção a cada missão e alternar os papéis na dupla.

## Missão M02 — 15/11

- Integrantes e papéis: Programação = Kauã. Testes e revisão = Samuel.
- Objetivo: Implementar as funções básicas da lista simplesmente encadeada.
- O que implementamos: As funções lse_criar, lse_tamanho, lse_primeiro e lse_destruir.
- Decisão técnica e justificativa: Utilizamos malloc para criar a lista, NULL e 0 para inicializar os campos e free para liberar a memória da lista vazia.
- Problema encontrado e solução: O projeto estava sem os arquivos lse.c e lse.h. Recuperamos esses arquivos do kit inicial sem substituir o código da M01.
- Teste após implementação: M02: teste de contrato passou.
- Evidências de testes: Compilamos com GCC e executamos TESTE_INCREMENTAL_M02.c com o make do professor. Antes da implementação o teste falhou: Assertion l != NULL failed em teste_lista_vazia, porque lse_criar devolvia NULL. Depois da implementação, passou.
- Próxima ação: Iniciar a missão03

## Missão M03 - 16/11
- Integrantes e papéis: Programação = Samuel. Testes e revisão = Kauã.
- Objetivo: Criar e encadear nós, inserir no início atualizando inicio e tamanho, percorrer a lista com callback sem expor t_elem e destruir a lista liberando todos os nós. Também escrever testes de comportamento e registrar contratos, invariantes e decisões de memória.
- O que implementamos: lse_inserir_inicio , lse_percorrer  e  criar_elem_lse.
- Atualizações: lse_destruir, lse.h: acrescentamos typedef void (*t_lse_visitar)(void *carga); e a declaração de lse_percorrer.
- Decisão técnica e justificativa: Utilizamos malloc para criar cada nó (t_elem), que fica definido só em lse.c para a aplicação não enxergar o encadeamento. Usamos callbacks no lse_percorrer e no lse_destruir, assim a lista não precisa saber o tipo da carga. No lse_destruir, guardamos o prox antes do free de cada nó para não acessar memória já liberada. A lista libera os nós e o dono da carga libera a carga.
- Evidências de testes: Fizemos os testes da M03 para conferir a inserção no início da lista, a ordem dos elementos, o percurso e a destruição com callback. Também testamos a lista vazia e alguns casos com NULL. Executamos mingw32-make test_missoes no Windows e os testes da M02 e da M03 passaram. Tivemos um problema com o comando mkdir -p nos Makefiles, mas ajustamos para funcionar no Windows. O resultado final foi M03: todos os testes passaram.   
- Próxima ação: Iniciar a M04.

## Missão M04 - 20/11

- Integrantes e papéis: Programação = Samuel. Testes e revisão = Kauã.
- Objetivo: Implementar a inserção no final da lista, a busca por chave e a remoção de elementos, mantendo a ordem e o tamanho correto da lista.
- O que implementamos: As funções lse_inserir_fim, lse_buscar, lse_remover e lse_remover_inicio.
- Decisão técnica e justificativa: Mantivemos os nós dentro de lse.c e utilizamos uma função comparadora para buscar e remover elementos de diferentes tipos. Nas remoções, liberamos apenas o nó, sem liberar a carga, pois ela pode ser utilizada em outra parte do programa.
- Problema encontrado e solução: Durante os testes, tivemos uma falha na comparação da ordem dos elementos. O problema estava no teste, pois depois de reinserir um elemento, não atualizamos o vetor esperados. Corrigimos essa parte sem precisar modificar a implementação.
- Evidências de testes: Testamos a inserção no fim, a busca, a remoção no início, meio e fim, valores repetidos, lista vazia, elemento único e argumentos inválidos. Executamos mingw32-make -B test_missoes no Windows e os testes da M02, M03 e M04 passaram, sem erros ou avisos na compilação.
- Próxima ação: Conferir os arquivos da entrega e preparar o ZIP final da M04.

## Missão M05 - 23/11

- Integrantes e papéis: Programação = Kauã. Testes e revisão = Samuel.
- Objetivo: Implementar a inserção ordenada com um comparador genérico, mantendo a lista ordenada, os empates na ordem de chegada e o tamanho correto, sem expor t_elem.
- O que implementamos: A função lse_inserir_ordenado, que antes era só um stub, e o arquivo test_m05.c com os testes da missão.
- Decisão técnica e justificativa: Utilizamos dois ponteiros (ant e cam) para percorrer a lista e ligar o novo nó na posição certa, o que funciona para lista vazia, início, meio e fim sem casos especiais. O comparador é chamado como cmp(carga_existente, carga_nova) e o laço avança enquanto o resultado for menor ou igual a zero, assim os empates ficam na ordem de chegada. A ordem crescente ou decrescente é definida pelo comparador, que pode ter os argumentos trocados.
- Evidências de testes: Executamos `mingw32-make test_m05` no Windows e o resultado foi `M05: todos os testes passaram.` Também executamos `mingw32-make -f missoes/M03/Makefile.incremental test_m03` e `mingw32-make -f missoes/M04/Makefile.incremental test_m04`, ambos com todos os testes aprovados. Por fim, executamos `mingw32-make test`, que retornou `test_musica: OK`.
 
- Próxima ação: Conferir os arquivos da entrega e preparar o ZIP final da M05.

## Missão M06 - 25/11

- Integrantes e papéis: Programação = Samuel. Testes e revisão = Kauã.
- Objetivo: Implementar uma pilha genérica LIFO por composição, reutilizando a lista das missões anteriores, com tipo opaco, topo sem remover e tratamento de pilha vazia e NULL.
- O que implementamos: As funções pilha_criar, pilha_empilhar, pilha_desempilhar, pilha_topo e pilha_destruir, delegando para lse_criar, lse_inserir_inicio, lse_remover_inicio, lse_primeiro e lse_destruir. Também escrevemos o teste próprio teste_intercalacao no test_m06.c.
- Decisão técnica e justificativa: Utilizamos composição: a pilha guarda uma lista e só chama as funções públicas de lse.h, sem acessar os nós e sem repetir o encadeamento. O topo é o primeiro elemento da lista, pois inserir e remover no início é O(1). A pilha não copia cargas, e na destruição o callback é opcional para respeitar quem é o dono de cada carga. Em pilha_criar, se a lista falhar, liberamos a pilha já alocada.
- Evidências de testes: Executamos `make -B test_missoes` e os testes da M02, M03, M04, M05 e M06 passaram, sem erros ou avisos na compilação. Testamos o LIFO, o topo sem remover, as pilhas independentes, a propriedade das cargas, os ponteiros NULL e a intercalação de operações com reaproveitamento da pilha depois de esvaziada.
- Próxima ação: Fazer missão 07.

## Missão M07 - 27/11

- Integrantes e papéis: Programação = Kauã. Testes e revisão = Samuel.
- Objetivo: Implementar a navegação entre músicas (anterior e avançar) com duas instâncias independentes da pilha da M06, mantendo a representação privada, sem liberar músicas e preservando o estado quando empilhar falhar.
- O que implementamos: O arquivo include/player.h e o src/player.c, com as funções player_criar, player_reproduzir, player_anterior, player_avancar, player_atual e player_destruir. Também escrevemos o teste próprio teste_repeticao_no_historico no test_m07.c.
- Decisão técnica e justificativa: Utilizamos composição com duas pilhas (histórico e avanço) e uma referência para a música atual, usando só a interface pública de pilha.h. Nas operações de navegação, empilhamos no destino antes de remover da origem, para que uma falha de alocação deixe o estado intacto. O player só guarda referências, então as pilhas são destruídas com callback NULL e as músicas pertencem a quem as criou. Não armazenamos NULL nas pilhas.
- Evidências de testes: Executamos os testes da M07 no Windows utilizando GCC. O teste individual passou com a mensagem "M07: todos os testes passaram.". Também executamos a regressão manual das missões M02, M03, M04, M05, M06, M07 e M08, e todas passaram, sem erros ou avisos de compilação.
- Próxima ação: Fazer missão 08.

## Missão M08 - 30/11

- Integrantes e papéis: Programação = Samuel. Testes e revisão = Kauã.
- Objetivo: Implementar uma fila genérica FIFO por composição com a lista, e otimizar a inserção no final da lista com um ponteiro fim, sem mudar a API nem os contratos anteriores.
- O que implementamos: As funções fila_criar, fila_enfileirar, fila_desenfileirar, fila_frente e fila_destruir, delegando para lse_criar, lse_inserir_fim, lse_remover_inicio, lse_primeiro e lse_destruir. Depois acrescentamos o ponteiro fim na estrutura privada da lista e atualizamos todas as operações que alteram a lista: criar, inserir no início, no fim e ordenado, e remover do início e por chave.
- Decisão técnica e justificativa: Utilizamos composição: a fila guarda uma lista, usa a frente como o primeiro elemento e enfileira no final. A otimização guarda o ponteiro fim só na representação privada, então enfileirar passou de O(n) para O(1) sem mudar a API. Em lse_inserir_fim, o novo nó agora é ligado diretamente ao último pelo ponteiro fim, sem laço de percurso (inspecionamos o código): antes, o laço while (cam->prox != NULL) percorria cerca de n nós. Os testes funcionais não provam a complexidade, por isso a conferência foi feita pela leitura do código. Em lse_remover, o nó anterior passa a ser o fim quando o último nó é removido, e em lse_inserir_ordenado o fim é atualizado quando a inserção chega ao final, inclusive em empates. A fila não copia cargas, e a destruição tem callback opcional.
- Evidências de testes: Executamos make test_m08 antes da implementação da src/fila.c, e o teste falhou como esperado (test_m08_incremental: missoes/M08/test_m08.c:21: fifo: Assertion 'f&&g' failed.). Após implementar src/fila.c e atualizar src/lse.c com o ponteiro fim, executamos novamente make test_m08 (M08: testes aprovados) e make test_missoes para regressão, passando todos os testes sem erros ou avisos de compilação (-std=c11 -Wall -Wextra -Wpedantic).
- Próxima ação: Fazer missão 09.
## Missão M09 - 06/12

- Integrantes e papéis: Programação = Kauã. Testes e revisão = Samuel.
- Objetivo: Integrar a fila FIFO ao player sem misturar a fila com o histórico e o avanço.
- O que foi implementado: player_enfileirar, player_proxima e player_proximo, além da criação e destruição da fila dentro do player.
- Decisão técnica e justificativa: Mantivemos a composição das estruturas. Consultamos a frente e chamamos player_reproduzir antes de desenfileirar, assim se a reprodução falhar não perdemos a música da fila.
- Problema encontrado e solução: O teste inicial não compilava porque as novas funções ainda não existiam. Também foi necessário acrescentar fila.c ao Makefile da M07 para ligar o player atualizado. No Windows, tivemos um problema com o comando mkdir -p ao executar mingw32-make test_m09. Ajustamos os Makefiles para funcionar no Windows e no Linux, sem alterar os códigos em C.
- Evidências de testes: make -B test_m09, make -B test test_missoes all e make demo_m09 no Linux, com todos os testes aprovados após a implementação. Depois executamos `mingw32-make test_m09` e `mingw32-make -B test test_missoes` no Windows e todos os testes da M01 até a M09 passaram, sem erros ou avisos na compilação. Também executamos `mingw32-make demo_m09` e a demonstração apresentou a ordem esperada, mantendo a fila independente do histórico e do avanço.
- Próxima ação: Apresentar a demonstração e iniciar a missão de persistência.

## Missão M10 - 06/12

- Integrantes e papéis: Programação = Samuel. Testes e revisão = Kauã.
- Objetivo: Salvar a biblioteca em arquivo textual e reconstruir em outra execução, mantendo o player temporário.
- O que implementamos: include/persistencia.h e src/persistencia.c com biblioteca_salvar e biblioteca_carregar. Acrescentamos o teste próprio teste_limites e a demonstração demo_m10.c.
- Decisão técnica e justificativa: Utilizamos lse_percorrer para validar e escrever com fprintf, sem mudar a LSE. Na leitura usamos fgetc para detectar NUL, strtol para validar os números e lse_inserir_fim para manter a ordem. Em erro liberamos a lista parcial. Na troca preparamos a biblioteca e o player novos antes de destruir os antigos.
- Problema encontrado e solução: Antes da implementação, make test_m10 falhou por falta de src/persistencia.c. Adaptamos apenas o Makefile da M10 ao padrão Windows e Linux já utilizado na M09. Usamos rb na leitura para tratar os bytes do arquivo sem conversões do Windows.
- Evidências de testes: Executamos make -B test test_missoes demo_m10 e make test_m10 no Linux. Todos os testes passaram sem erros ou avisos na compilação. A demonstração recuperou as duas músicas em outra execução. No Windows executamos `mingw32-make test_m10`, `mingw32-make -B test test_missoes` e `mingw32-make demo_m10`. Todos os testes da M01 até a M10 passaram sem erros ou avisos. Nas duas execuções da demonstração apareceram as mesmas músicas na mesma ordem. Falhas de alocação e escrita tardia foram revisadas no código, não simuladas.
- Próxima ação: Finalizar o Git e fazer a missão 11.

## Missão M11 - 07/12

- Integrantes e papéis: Programação = Kauã. Testes e revisão = Samuel.
- Objetivo: Integrar a aplicação e consolidar os testes para a M12.
- O que implementamos: Menu em src/miniplayer.c, ligação dos módulos no Makefile e teste próprio test_m11_proprio.c, com alvo no Makefile.incremental da M11.
- Decisão técnica e justificativa: Mantivemos as interfaces anteriores e usamos ID e ocorrência para distinguir duplicatas. Preparamos biblioteca e player novos antes da troca para preservar a sessão em falha. Destruímos o player antes da biblioteca.
- Problema encontrado e solução: A aplicação inicial não ligava musica.c, player.c e persistencia.c. Atualizamos o Makefile. Durante a demonstração, a consulta ao arquivo na raiz falhou por caminho incorreto; usamos data/biblioteca.txt, sem alteração no código.
- Evidências de testes: No Windows, a compilação inicial e a regressão M01–M10 passaram. Após a integração, executamos mingw32-make -B, test, test_m11, test_m11_proprio e test_missoes (alvos de mingw32-make). Todos passaram sem erros ou avisos. O cenário manual de navegação e a persistência em duas execuções foram aprovados. No Linux, make test_m11_san passou sem diagnósticos de ASan e UBSan.
- Validação final: Após revisar a legibilidade do código, executamos mingw32-make -B, mingw32-make test e mingw32-make test_missoes no Windows. Todos passaram sem erros ou avisos. No teste manual de arquivo inválido, o programa informou "Falha ao carregar. Sessao mantida.", manteve A como atual e B na frente da fila, reproduziu B, manteve C na fila e listou A, B e C. Salvamos novamente a biblioteca válida e encerramos. Reexecutamos make test_m11_san no Linux, com código de saída 0 e sem diagnósticos.
- Próxima ação: Ensaiar a M12 e realizar o commit final, registrando o hash no modelo de relatório.
