# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Armazena os dados de cada música | biblioteca padrão |
| lse | Lista simplesmente encadeada genérica | biblioteca padrão |
| miniplayer | Apresentação do projeto | biblioteca padrão |

## Diagrama de dependências

O módulo musica é responsável pelos dados das músicas.
O módulo lse trabalha com nós genéricos e utiliza void * para armazenar as cargas, sem depender diretamente do módulo musica.
O tipo t_elem fica definido apenas dentro de src/lse.c, sem ser exposto aos outros arquivos.

## Decisões técnicas
- Por que `void *`? Utilizamos void * para permitir armazenar diferentes tipos de dados na lista.
- Quem é dono das cargas? A lista controla a memória dos nós. A liberação das cargas depende de quem criou os dados ou do callback informado na destruição.
- Como tratar referências compartilhadas? Quando existem referências compartilhadas, precisamos evitar liberar a mesma carga mais de uma vez.
- Quando adicionar ponteiro `fim`? Mantivemos a inserção no fim percorrendo a lista, sem adicionar um ponteiro fim nesta etapa.

## M02 - Lista Simplesmente Encadeada

Na M02, implementamos as funções lse_criar, lse_tamanho, lse_primeiro e lse_destruir para listas vazias.

- lse_criar: cria uma lista vazia usando malloc.
- lse_tamanho: retorna a quantidade de elementos da lista.
- lse_primeiro: retorna a carga do primeiro elemento ou NULL.
- lse_destruir: libera a memória de uma lista vazia.

### Decisões técnicas

- Utilizamos void * para permitir que a lista armazene diferentes tipos de dados.
- A lista é responsável por seus nós, mas as cargas podem pertencer a outras partes do programa.
- As referências compartilhadas precisam ser controladas para evitar liberar a mesma memória duas vezes.
- O ponteiro fim poderá ser adicionado futuramente para facilitar a inserção no final da lista.

### Revisão e testes

- Revisão do código: O comportamento está de acordo, com o contratos.md, mas a função lse_destruir não verifica se a lista está vazia
- Execução dos testes: Teste antes da implementação, falhou e pós implementação funcinou.

## M03 - Encadeamento e Percurso da Lista

Na M03, implementamos a criação e o encadeamento de nós (t_elem), a inserção no início da lista, a consulta do tamanho e do primeiro elemento, o percurso por callback e a liberação completa da cadeia de nós.
Na M03, fizemos as inserções separadamente para conseguir verificar o tamanho da lista, o primeiro elemento e o percurso, seguindo os testes pedidos pelo professor. Para uma quantidade maior de elementos, poderíamos usar um `while` para repetir as inserções e verificações sem precisar escrever cada uma separadamente. Como os testes da M03 utilizam poucos elementos, mantivemos dessa forma.

- lse_inserir_inicio: aloca um novo nó (t_elem) com malloc, aponta-o para o antigo inicio, atualiza inicio e incrementa tamanho.
- lse_tamanho: retorna a quantidade de elementos da lista. Se a lista for NULL, retorna 0.
- lse_primeiro: retorna a carga do primeiro elemento. Se a lista for NULL ou estiver vazia, retorna NULL.
- lse_percorrer: percorre a lista do início ao fim e invoca o callback visitar(carga) para cada nó, sem expor t_elem.
- lse_destruir: guarda o ponteiro prox, chama destruir_carga(carga) caso o callback seja diferente de NULL e libera cada nó com free, finalizando com free(l).

### Decisões técnicas

- Mantivemos t_elem e os campos de struct lse restritos a src/lse.c para preservar o encapsulamento e o tipo opaco t_lse.
- Atualizamos lse_destruir para percorrer toda a cadeia de nós, guardando prox antes de chamar free(cam).
- Atualizamos lse_primeiro para retornar l->inicio->carga quando a lista possui elementos, garantindo acesso à carga do primeiro nó sem expor o ponteiro interno t_elem.
- Atualizamos include/lse.h acrescentando os tipos de callback t_lse_visitar e t_lse_destruir_carga e a declaração de lse_percorrer, alinhando as assinaturas ao padrão da disciplina.
- Nas funções lse_tamanho e lse_primeiro, verificamos se a lista é NULL antes de acessar seus dados, evitando erros ao consultar uma lista nula.
- Mantivemos a separação de responsabilidades na memória: a LSE aloca e libera apenas os nós e o descritor da lista, enquanto a liberação das cargas depende do dono do dado ou do callback passado para lse_destruir.

### Revisão e testes

- Revisão do código: Conferimos as funções da M03 e fizemos testes para verificar a inserção dos elementos, a ordem da lista, o percurso e a destruição usando callback. Também testamos a lista vazia e alguns casos com NULL.

- Execução dos testes: Executamos `mingw32-make test_missoes` no Windows. Os testes da M02 e da M03 passaram, sem erros na compilação. Precisamos apenas ajustar o comando de criação da pasta build nos Makefiles para funcionar no Windows.

## M04 - Inserção no Fim, Busca e Remoção

Na M04, foram implementadas as funções lse_inserir_fim, lse_buscar, lse_remover e lse_remover_inicio. Essas funções permitem inserir elementos no final da lista, buscar uma carga e remover elementos.

- lse_inserir_fim: cria um novo nó e coloca no final da lista, mantendo a ordem dos elementos e atualizando o tamanho.
- lse_buscar: percorre a lista usando uma função comparadora para encontrar a carga desejada, sem modificar os elementos.
- lse_remover: procura o elemento usando o comparador e remove apenas a primeira ocorrência, liberando o nó e retornando a carga.
- lse_remover_inicio: remove o primeiro nó da lista e retorna sua carga. Se a lista estiver vazia, retorna NULL.

### Decisões técnicas

- Mantivemos a estrutura dos nós dentro de src/lse.c, sem expor os dados internos da lista.
- Utilizamos callbacks de comparação para permitir buscas e remoções com diferentes tipos de dados.
- Na remoção, liberamos apenas o nó, pois a carga pode ser utilizada em outra parte do programa.
- Mantivemos a atualização do tamanho da lista após as inserções e remoções.

### Revisão e testes

- Revisão do código: Conferimos as funções implementadas na M04, verificando a ordem dos elementos, as buscas e as remoções. Também testamos valores repetidos, lista vazia e entradas inválidas.
- Execução dos testes: Executamos `mingw32-make -B test_missoes` no Windows. Os testes da M02, M03 e M04 passaram, sem erros ou avisos na compilação.

### Desenhos das listas - M04

**Lista vazia**

inicio --> NULL
tamanho = 0

Como a lista está vazia, não tem nenhum nó para remover. Então ela continua igual.

**Lista com um elemento**

Antes:
inicio --> [10 | NULL]
tamanho = 1

Depois de remover:
inicio --> NULL
tamanho = 0

Nesse caso, o inicio passa a ser NULL, porque era o único nó da lista.

**Lista com três elementos**

Antes:
inicio --> [10 | *] --> [20 | *] --> [30 | NULL]
tamanho = 3

Se removermos o primeiro:
inicio --> [20 | *] --> [30 | NULL]
tamanho = 2

O inicio passa a apontar para o 20.

Se removermos o elemento do meio, usando a lista original:
inicio --> [10 | *] --> [30 | NULL]
tamanho = 2

O próximo do 10 passa a apontar direto para o 30, pulando o 20.
Se removermos o último, também usando a lista original:

inicio --> [10 | *] --> [20 | NULL]
tamanho = 2

O próximo do 20 passa a ser NULL, porque agora ele é o último.

Em todas essas remoções, o tamanho diminui em 1. A gente libera só o nó removido e devolve a carga, sem liberar ela junto.

## M05 - Inserção Ordenada

Na M05, foi implementada a função lse_inserir_ordenado, que insere uma carga já na posição correta, sem precisar ordenar toda a lista depois de cada inserção.

A função percorre a lista usando dois ponteiros: ant (o nó anterior) e cam (o nó atual). Ela avança enquanto o comparador mostrar que o elemento existente é menor ou igual ao novo. Quando para, o novo nó é ligado entre ant e cam.

Pseudocódigo:

```
se lista ou comparador forem NULL: retorna 0
cria o nó novo (se falhar: retorna 0)
ant = NULL; cam = inicio
enquanto cam != NULL e comparar(cam->carga, carga_nova) <= 0:
    ant = cam; cam = cam->prox
novo->prox = cam
se ant == NULL: inicio = novo
senão: ant->prox = novo
tamanho++
retorna 1
```
### Decisões técnicas

- O comparador é chamado como cmp(carga_existente, carga_nova), com duas cargas, como o enunciado pede.
- Em caso de empate, o novo elemento entra depois dos iguais (estabilidade), por isso o laço avança enquanto o resultado for menor ou igual a zero. Assim a ordem de chegada dos elementos iguais é mantida.
- A função não cria cópia da carga. Aloca só o nó, como nas outras inserções.
- A função não corrige uma lista desordenada. Usar critérios diferentes nas inserções da mesma lista deixa a lista fora de ordem.
- A ordem crescente ou decrescente é definida pelo comparador. Para decrescente, usamos um comparador que chama o comparador original com os argumentos trocados, sem alterar lse.c.
- O caso da lista vazia não precisa de tratamento especial: o laço não executa, ant continua NULL e o novo vira o inicio.
- Com argumentos inválidos (lista ou comparador NULL), a função retorna 0 antes de alocar, e a lista não muda.

### Complexidade

- Tempo: O(n) no pior caso (a posição é o final da lista, então todos os nós são percorridos). No melhor caso (o novo é menor que todos), é O(1).
- Espaço: O(1) de memória extra, além do nó alocado para a carga.

### Questões de reflexão

- A inserção no início é O(1) porque só altera o inicio. A ordenada precisa percorrer a lista até encontrar a posição, o que pode passar por todos os n nós.
- Usar critérios diferentes em inserções da mesma lista deixa a lista sem ordem consistente, porque a função supõe que ela já está ordenada pelo mesmo critério e não corrige isso.
- O comparador permite ordenar por título, duração ou identificador trocando apenas a função passada. O lse.c não conhece t_musica.
- Elementos com chaves iguais mantêm a ordem de chegada, porque o novo entra depois dos iguais.

## M06 - Pilha por Composição

Na M06, foi implementada uma pilha genérica (LIFO) em `src/pilha.c`, reutilizando a lista das missões anteriores. A pilha não tem encadeamento próprio: ela guarda uma lista dentro de si e delega as operações para a interface pública da lista.

Relação de composição:

```
t_pilha  (struct pilha { t_lse *lista; }, privada em pilha.c)
   |
   +--> t_lse  (lista, privada em lse.c)
           |
           +--> nós t_elem (privados em lse.c)
```

O primeiro elemento da lista é o topo da pilha.

| Operação da pilha | Função da lista usada | Complexidade |
|---|---|---|
| pilha_criar | lse_criar | O(1) |
| pilha_empilhar | lse_inserir_inicio | O(1) |
| pilha_desempilhar | lse_remover_inicio | O(1) |
| pilha_topo | lse_primeiro | O(1) |
| pilha_destruir | lse_destruir | O(n), sem contar o callback |

### Desenho da pilha - atividade 1

Empilhar A, B, C:

topo --> [C | *] --> [B | *] --> [A | NULL]

Consultar o topo devolve C e não remove nada. A pilha continua igual.

Desempilhar (devolve C):

topo --> [B | *] --> [A | NULL]

Empilhar D:

topo --> [D | *] --> [B | *] --> [A | NULL]

Ordem de saída restante: D, B, A.

### Propriedade das cargas

- A pilha não copia as cargas. Ela guarda apenas os ponteiros.
- Desempilhar libera só o nó e devolve a carga: quem recebe a carga passa a ser o dono dela.
- Para as músicas do histórico, que pertencem à biblioteca, a pilha deve ser destruída com callback NULL. Assim só os nós, a lista e a pilha são liberados.
- Se a pilha for dona de cargas alocadas (cada uma com propriedade exclusiva), o callback pode liberá-las ao destruir a pilha.

### Decisões técnicas

- A pilha usa composição: toda a lógica de nós e ponteiros fica só em lse.c, e pilha.c chama apenas funções públicas da lista. Não acessa t_elem nem campos de t_lse.
- A estrutura `struct pilha` fica privada em pilha.c e o tipo é opaco em pilha.h.
- Em pilha_criar, se a lista não puder ser criada, o objeto pilha já alocado é liberado antes de retornar NULL.
- Usamos cargas não nulas, pois NULL como carga se confundiria com o retorno de pilha vazia (desempilhar e topo devolvem NULL quando está vazia).
- Em pilha_destruir, o objeto pilha é liberado depois da lista, e uma pilha NULL é uma operação sem efeito.

### Questões de reflexão

- Inserir e remover no início é O(1) porque só altera o ponteiro inicio, sem percorrer a lista. Remover no fim de uma LSE é O(n), porque é preciso percorrer até o penúltimo nó para ajustá-lo, já que cada nó só aponta para o próximo.
- Consultar o topo não pode remover a carga porque seria o mesmo que desempilhar. Quem só quer olhar o topo e decidir depois perderia o elemento.
- Destruir a pilha do histórico não deve liberar as músicas da biblioteca porque elas pertencem à biblioteca e continuam sendo usadas. Liberá-las deixaria a biblioteca com ponteiros inválidos (uso após free ou double free).
- Composição é usar a lista pronta, chamando suas funções públicas, e há uma única implementação do encadeamento. Duplicação seria reescrever nós e ponteiros dentro de pilha.c, com o mesmo código em dois lugares e o dobro de lugares para ter bugs.

### Revisão e testes

- Revisão do código: Conferimos que pilha.c usa só funções públicas de lse.h, que a estrutura é privada, que a criação trata a falha parcial e que a destruição libera o objeto pilha. Também conferimos o comportamento com pilha vazia e com ponteiros NULL.
- Execução dos testes: Executamos `make -B test_missoes` no Linux. Os testes da M02, M03, M04, M05 e M06 passaram, sem erros ou avisos na compilação.

## M07 - Histórico e Navegação

Na M07, foi implementado o player (`include/player.h` e `src/player.c`), que controla a navegação entre músicas usando duas instâncias independentes da pilha da M06. O player guarda a música atual, um histórico (músicas já tocadas) e um avanço (músicas para as quais se pode avançar depois de voltar).

Relação de composição:

t_player  (struct player, privada em player.c)
   |
   +--> atual      --> t_musica (pertence à biblioteca ou ao chamador)
   +--> historico  --> t_pilha --> t_lse
   +--> avanco     --> t_pilha --> t_lse


O player usa apenas a interface pública de `pilha.h`, sem acessar nós nem listas internas.

### Propriedade das músicas

- O player guarda só referências. As músicas pertencem à biblioteca (ou ao chamador, nos testes).
- player_destruir destrói as pilhas com callback NULL, então só libera os nós, as pilhas e o player, e as músicas continuam válidas.
- As pilhas nunca guardam NULL, pois NULL como carga se confundiria com o retorno de pilha vazia.

### Decisões técnicas

- Em player_reproduzir, a atual é empilhada no histórico antes de qualquer alteração. Só depois disso a nova música vira a atual e o avanço é esvaziado. Se empilhar falhar, o estado anterior fica intacto.
- Em player_anterior e player_avancar, o topo da origem é consultado antes de remover. A atual é empilhada no destino primeiro, e só depois o topo é removido da origem e a atual é trocada. Assim, se empilhar falhar, nada muda.
- Selecionar a mesma referência que já é a atual é sucesso sem alteração, e o avanço é preservado.
- A primeira reprodução não empilha NULL: só empilha a atual quando ela existe.
- Quando uma música diferente é selecionada, o avanço é esvaziado, pois deixa de fazer sentido avançar depois de escolher outro caminho.
- Os parâmetros inválidos (player NULL e música NULL em reproduzir) retornam 0 sem alterar nada, e player_atual retorna NULL com player NULL.

### Complexidade

| Operação | Custo |
|---|---|
| player_criar | O(1) |
| player_anterior | O(1) |
| player_avancar | O(1) |
| player_atual | O(1) |
| player_reproduzir | O(1) sem avanço ou com a mesma música; O(k) quando o avanço é esvaziado (k = tamanho do avanço) |
| player_destruir | O(h + k) (h = tamanho do histórico, k = tamanho do avanço) |

### Questões de reflexão

- Anterior e avançar custam O(1) porque cada uma faz um número fixo de operações de pilha (consultar o topo, empilhar e desempilhar), e cada uma delas é O(1), qualquer que seja o tamanho das pilhas.
- Selecionar outra música pode custar O(k) porque o avanço precisa ser esvaziado, e isso desempilha os k elementos, um por um.
- Para impedir referências pendentes se a biblioteca excluir uma música, a biblioteca deveria avisar o player antes de excluir, para ele retirar todas as ocorrências da música (a atual, o histórico e o avanço), por exemplo reconstruindo as pilhas sem ela. Outra opção seria guardar identificadores em vez de ponteiros e buscar a música na biblioteca ao navegar. Nesta missão não excluímos músicas enquanto estão referenciadas.
- Sim, a mesma música pode aparecer em posições diferentes do histórico, pois a pilha guarda referências e não um conjunto. Por exemplo, reproduzir A, B, A, B deixa A duas vezes no histórico. Só não é empilhada duas vezes seguidas quando se seleciona a mesma música que já é a atual.

### Revisão e testes

- Revisão do código: Conferimos a representação privada do player, a utilização de duas pilhas independentes e o uso exclusivo da interface pública de pilha.h. Também verificamos que o player não libera as músicas e que as operações de navegação só removem elementos da pilha de origem depois de conseguir empilhar no destino.
- Testes: Executamos os testes individuais da M07 no Windows utilizando GCC. Também executamos a regressão manual das missões M02 até M08. Todos os testes passaram, sem erros ou avisos de compilação.
- Falhas de alocação: A análise do código confirmou que, se uma operação de empilhamento falhar, o estado anterior é preservado. Essa situação foi analisada pelo código, não simulada por um teste automatizado.


## M08 - Fila e Otimização da LSE

Na M08, foi implementada uma fila genérica (FIFO) em `src/fila.c`, reutilizando a lista das missões anteriores, e depois a inserção no final da lista foi otimizada com um ponteiro fim, sem mudar a API.

Relação de composição:

```
t_fila  (struct fila { t_lse *lista; }, privada em fila.c)
   |
   +--> t_lse  (lista, privada em lse.c)
           |
           +--> nós t_elem (privados em lse.c)
```

O primeiro elemento da lista é a frente da fila e a inserção é feita no final da lista.

| Operação da fila | Função da lista usada |
|---|---|
| fila_criar | lse_criar |
| fila_enfileirar | lse_inserir_fim |
| fila_desenfileirar | lse_remover_inicio |
| fila_frente | lse_primeiro |
| fila_destruir | lse_destruir |

### Desenho da fila - atividade 1

Enfileirar A, B, C:

frente --> [A | *] --> [B | *] --> [C | NULL]

Desenfileirar (devolve A):

frente --> [B | *] --> [C | NULL]

Desenfileirar (devolve B):

frente --> [C | NULL]

Enfileirar D:

frente --> [C | *] --> [D | NULL]

Ordem de saída restante: C, D.

### Propriedade das cargas

- A fila não copia as cargas. Ela guarda apenas os ponteiros.
- Desenfileirar libera só o nó e devolve a carga: quem recebe a carga passa a ser o dono dela.
- Destruir a fila com callback NULL libera só os nós, a lista e a fila, e as cargas continuam intactas.
- Se a fila for dona das cargas, o callback libera as que ainda estiverem na fila ao destruí-la.
- Seguindo a política da lista, usamos cargas não nulas, pois NULL se confundiria com o retorno de fila vazia.

### Complexidade anterior e posterior

Antes da otimização, enfileirar era O(n), porque fila_enfileirar chamava lse_inserir_fim, que percorria os n nós até chegar ao último. Depois da otimização, passa a ser O(1).

| Operação | Antes | Depois |
|---|---|---|
| Enfileirar | O(n) | O(1) |
| Desenfileirar / frente | O(1) | O(1) |
| Inserir ordenado / remover por chave (pior caso) | O(n) | O(n) |
| Destruir | O(n) | O(n) |

Os custos desconsideram callbacks e assumem alocação de custo constante. O ponteiro adicional ocupa espaço O(1) por lista.

### Ponteiro fim na lista

Foi acrescentado t_elem *fim apenas na representação privada de struct lse. O lse.h e os contratos anteriores não foram modificados.

Invariantes:

- Lista vazia: inicio é NULL, fim é NULL e tamanho é 0.
- Lista não vazia: inicio e fim não são nulos, fim é alcançável a partir de inicio, fim->prox é NULL e o número de nós é igual a tamanho.
- Lista com um nó: inicio é igual a fim.

Revisão de todas as operações que alteram a estrutura:

| Operação | O que muda no fim |
|---|---|
| lse_criar | fim começa NULL |
| lse_inserir_inicio | Se a lista estava vazia, o novo nó também vira o fim |
| lse_inserir_fim | O antigo último nó passa a apontar para o novo (se havia), e o novo vira o fim |
| lse_inserir_ordenado | Se o novo nó entra no final (inclusive em empates), ele vira o fim |
| lse_remover_inicio | Se a lista fica vazia, o fim passa a ser NULL |
| lse_remover | Se remove o último nó, o fim passa a ser o nó anterior (NULL se era o único) |
| lse_destruir | Libera todos os nós e a lista, sem nada a atualizar |

As operações lse_buscar, lse_percorrer, lse_primeiro e lse_tamanho não alteram a estrutura. Em todas as inserções a alocação do nó acontece antes de qualquer alteração, então uma falha não modifica a lista.

### Decisões técnicas

- A fila usa composição: toda a lógica de nós e ponteiros fica só em lse.c, e fila.c chama apenas funções públicas da lista. Não acessa t_elem nem campos de t_lse.
- A estrutura struct fila fica privada em fila.c e o tipo é opaco em fila.h.
- Em fila_criar, se a lista não puder ser criada, o objeto fila já alocado é liberado antes de retornar NULL.
- O ponteiro fim fica só na representação privada da lista.
- Em lse_remover, o nó anterior (ant) já era guardado, e ele que passa a ser o fim quando o último nó é removido.
- Em lse_inserir_ordenado, o fim é atualizado quando a posição de inserção chega ao final da lista (cam é NULL), o que inclui a lista vazia e os empates.

### Revisão e testes

- Revisão do código: Conferimos que src/fila.c define struct fila privadamente contendo apenas t_lse *lista, delega todas as operações às funções públicas de include/lse.h (lse_criar, lse_inserir_fim, lse_remover_inicio, lse_primeiro e lse_destruir), trata falhas parciais na criação e ignora ou retorna 0/NULL para ponteiros inválidos sem expor nós internos. Também inspecionamos src/lse.c e confirmamos que lse_inserir_fim liga o novo nó diretamente ao último via l->fim->prox sem nenhum laço de percurso (O(1)), enquanto todas as mutações preservam os invariantes de inicio, fim e tamanho.
- Execução dos testes: Executamos make test_m08 antes da implementação de src/fila.c, e o teste falhou como esperado (test_m08_incremental: missoes/M08/test_m08.c:21: fifo: Assertion 'f&&g' failed.). Após implementar src/fila.c e otimizar src/lse.c com o ponteiro fim, executamos novamente make test_m08 (M08: testes aprovados) e make test_missoes para regressão, passando todos os testes sem erros ou avisos de compilação.


## M09

Integramos a fila da M08 ao player da M07. A estrutura privada agora guarda atual, historico, avanco e fila. Continuamos usando apenas as funções públicas de pilha.h e fila.h.

```
Biblioteca (LSE) -> músicas
Player -> atual (referência)
       -> histórico (pilha)
       -> avanço (pilha)
       -> fila (FIFO)
```

A biblioteca é dona das músicas. O player guarda referências e deve ser destruído antes da biblioteca. Na demonstração usamos uma LSE como biblioteca, buscando as músicas pelo id.

| Ação | Histórico | Atual | Avanço | Fila |
|---|---|---|---|---|
| Reproduzir A | - | A | - | - |
| Enfileirar B,C | - | A | - | B,C |
| Próximo | A | B | - | C |
| Anterior | - | A | B | C |
| Próximo | A | C | - | - |
| Avançar (falha) | A | C | - | - |

Consultamos a frente antes de chamar player_reproduzir e só retiramos a entrada se a reprodução passar. Se o empilhamento falhar, a reprodução retorna antes de mudar o estado e a fila fica intacta. Se a música já for a atual, retiramos uma entrada sem mudar as pilhas. A fila não interfere nas operações anterior e avançar.

Na criação, se a fila falhar, liberamos as duas pilhas e o player. Na destruição usamos callback NULL nas três estruturas para não liberar as músicas.

Enfileirar e consultar a próxima são O(1), próximo é O(k+1), sendo k o tamanho do avanço a limpar. Anterior e avançar continuam O(1). Destruir é O(h+a+q+1), com h, a e q sendo os tamanhos das duas pilhas e da fila. Consideramos alocação constante.

## M10

Criamos o módulo persistencia usando a interface pública da LSE e o TAD Música, sem alterar os módulos anteriores.

```
Biblioteca (LSE) -> percurso -> persistencia -> arquivo
Biblioteca (LSE) <- inserção <- persistencia <- arquivo
```

Validamos todas as músicas antes de abrir com w. Usamos dois percursos, um para validar e outro para escrever com fprintf. Como o callback recebe somente a carga, usamos FILE * e um indicador de erro privados, reiniciados a cada chamada. A solução é sequencial e não reentrante nem thread-safe.

Na leitura usamos fgetc e um buffer de 256 bytes. Abrimos com rb para evitar conversões do Windows, mantendo o formato textual e tratando LF e CRLF no código. Separamos quatro campos sem perder os vazios e usamos strtol com verificação de intervalo e consumo integral. Inserimos no fim para preservar a ordem e duplicatas.

Na demonstração preparamos a nova biblioteca e um novo player antes de trocar. Se falhar, mantemos os anteriores. Destruímos o player antes da biblioteca, pois ele guarda referências. A fila, histórico, avanço e música atual não são salvos.

Salvar, carregar e destruir a lista parcial são O(n), pois os campos são limitados e a inserção no fim é O(1) desde a M08. A memória auxiliar é O(1), além da lista carregada que ocupa O(n).

### Reflexão

Não gravamos ponteiros porque os endereços não são válidos em outra execução. Em arquivo inválido fechamos o arquivo e destruímos a lista parcial com musica_destruir; se a inserção falhar, liberamos também a música não inserida. Validar antes de abrir com w evita apagar o arquivo por registro inválido. Falhas de escrita ainda podem deixar arquivo parcial; uma extensão seria escrever em arquivo temporário e substituir o original somente após sucesso. Não implementamos essa extensão.

### Revisão e testes

Executamos os testes da M10 e a regressão da M01 até a M10 no Windows com mingw32-make. Todos passaram sem erros ou avisos. Na demonstração as duas execuções mostraram as mesmas músicas e na mesma ordem. A LSE e os outros TADs não foram alterados.

## M11

Integramos os módulos anteriores em src/miniplayer.c, mantendo main.c e as interfaces públicas. O Makefile liga todos os módulos à aplicação.

```
main -> miniplayer (menu)
     -> biblioteca (LSE) -> músicas
     -> player -> atual, histórico, avanço e fila
     -> persistencia -> data/biblioteca.txt
```

A biblioteca possui as músicas e o player guarda referências. Pilha e fila utilizam a LSE, sem acessar seus nós privados. A reprodução é simulada e não oferecemos exclusão de músicas.

O cadastro insere no fim da biblioteca. A busca usa ID e ocorrência (a partir de 1), permitindo distinguir IDs repetidos pela ordem de cadastro. O menu valida linhas, números e campos de texto antes de utilizar os TADs.

Ao carregar, criamos a nova biblioteca e depois um player vazio. Se qualquer criação falhar, preservamos a sessão anterior e liberamos os recursos novos. No sucesso destruímos primeiro o player antigo, depois a biblioteca antiga, e assumimos os novos objetos. A mesma ordem de destruição é usada ao sair.

### Revisão e testes

A integração, a regressão e o teste próprio passaram no Windows. A biblioteca foi recuperada em outra execução, com campos e ordem preservados e player vazio. O teste oficial com ASan e UBSan passou no Linux sem diagnósticos. Não criamos novos TADs.
