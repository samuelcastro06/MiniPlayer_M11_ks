# Contratos dos TADs
Este documento apresenta os contratos das funções implementadas nas missões M01, M02, M03 e M04, mostrando os parâmetros, retornos, uso da memória, invariantes e testes realizados.

## Invariantes da LSE
- `tamanho >= 0`.
- `tamanho == 0` se e somente se `inicio == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.


## M01 - Memória e Música (11/11)

### Função musica_criar

**Nome e assinatura:**

`t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao);`

**Pré-condições:**
- `titulo` e `artista` devem ser strings válidas.

**Pós-condições:**
- Se a alocação funcionar, uma nova música será criada na memória.
- Os dados da música serão armazenados na estrutura.
- O título e o artista terão no máximo 79 caracteres, terminando com `'\0'`.

**Valor de retorno:**
- Sucesso: retorna o ponteiro para a música criada.
- Falha na alocação: retorna `NULL`.

**Quem aloca/libera a memória:**
- `malloc` reserva a memória da música.
- Quem recebe o ponteiro fica responsável por liberar a memória posteriormente usando `musica_destruir()`.

**Invariantes preservadas:**
- Os vetores de título e artista respeitam o limite de 80 posições.
- As strings armazenadas terminam com `'\0'`.

**Testes associados:**
- `tests/test_musica.c`
- Resultado: `test_musica: OK`.

### Função musica_destruir

**Nome e assinatura:**

`void musica_destruir(void *carga);`

**Pré-condições:**
- `carga` deve ser diferente de `NULL`.
- Deve apontar para uma música alocada dinamicamente que ainda não foi liberada.

**Pós-condições:**
- A memória reservada para a música é liberada.
- A memória liberada não pode mais ser acessada.

**Valor de retorno:**
- Não retorna nenhum valor (`void`).

**Quem aloca/libera a memória:**
- A memória é reservada anteriormente por `musica_criar()`.
- `musica_destruir()` utiliza `free` para liberar essa memória.

**Invariantes preservadas:**
- A memória liberada não deve ser utilizada novamente.
- O ponteiro de quem chamou a função não é alterado automaticamente para `NULL`.

**Testes associados:**
- `tests/test_musica.c`
- Resultado: `test_musica: OK`.

## M02 - Lista Simplesmente Encadeada

### lse_criar

- Nome e assinatura: `t_lse *lse_criar(void);`
- Pré-condições: Nenhuma.
- Pós-condições: Cria uma lista vazia, com inicio NULL e tamanho 0.
- Retorno: Ponteiro da lista ou NULL se a alocação falhar.
- Memória: Usa malloc para criar a lista. Depois deve ser liberada com lse_destruir.
- Invariantes: A lista começa vazia e com tamanho 0.
- Testes: `missoes/M02/TESTE_INCREMENTAL_M02.c` (`teste_lista_vazia`, `teste_listas_independentes`, `teste_tamanho_nao_altera`, `teste_primeiro_nao_altera`, `teste_lista_nula` e `teste_criar_destruir_repetido`). Resultado: `M02: teste de contrato passou.`

### lse_tamanho

- Nome e assinatura: `int lse_tamanho(const t_lse *l);`
- Pré-condições: A lista deve ser válida ou NULL.
- Pós-condições: Não altera a lista.
- Retorno: Quantidade de elementos ou 0 se a lista for NULL.
- Memória: Não aloca nem libera memória.
- Invariantes: Mantém o tamanho e os elementos da lista.
- Testes: `missoes/M02/TESTE_INCREMENTAL_M02.c` (`teste_lista_vazia`, `teste_listas_independentes`, `teste_tamanho_nao_altera`, `teste_primeiro_nao_altera`, `teste_lista_nula` e `teste_criar_destruir_repetido`). Resultado: `M02: teste de contrato passou.`
### lse_primeiro

- Nome e assinatura: `void *lse_primeiro(const t_lse *l);`
- Pré-condições: A lista deve ser válida ou NULL.
- Pós-condições: Não altera a lista.
- Retorno: Ponteiro da primeira carga ou NULL se a lista estiver vazia.
- Memória: Não aloca nem libera memória.
- Invariantes: Mantém os elementos e a estrutura da lista.
- Testes: `missoes/M02/TESTE_INCREMENTAL_M02.c` (`teste_lista_vazia`, `teste_listas_independentes`, `teste_tamanho_nao_altera`, `teste_primeiro_nao_altera`, `teste_lista_nula` e `teste_criar_destruir_repetido`). Resultado: `M02: teste de contrato passou.`

### lse_destruir

- Nome e assinatura: `void lse_destruir(t_lse *l, void (*destruir)(void *));`
- Pré-condições: Na M02, a lista deve estar vazia ou ser NULL.
- Pós-condições: Libera a memória da lista vazia.
- Retorno: Não retorna valor.
- Memória: Utiliza free para liberar a lista.
- Invariantes: Não libera cargas de terceiros. O ponteiro original não recebe NULL automaticamente.
- Testes: `missoes/M02/TESTE_INCREMENTAL_M02.c` (`teste_lista_vazia`, `teste_listas_independentes`, `teste_tamanho_nao_altera`, `teste_primeiro_nao_altera`, `teste_lista_nula` e `teste_criar_destruir_repetido`). Resultado: `M02: teste de contrato passou.`

## M03 - Construção e percurso da lista

### lse_inserir_inicio

- Nome e assinatura: `int lse_inserir_inicio(t_lse *l, void *c);`
- Pré-condições: A lista deve ser válida. Se for NULL, a função falha. A carga pode ser NULL.
- Pós-condições: Cria um novo nó que passa a ser o primeiro. O prox do novo nó aponta para o antigo primeiro e o tamanho aumenta em 1.
- Retorno: 1 em caso de sucesso. 0 se a lista for NULL ou se a alocação do nó falhar (a lista não é alterada).
- Memória: Usa malloc para criar o nó (t_elem), que é liberado por lse_destruir. A carga não é copiada e continua pertencendo a quem a criou.
- Invariantes: tamanho > 0 e inicio diferente de NULL após a inserção. O último nó continua apontando para NULL e há exatamente tamanho nós alcançáveis.
- Testes: missoes/M03/test_m03.c (teste_encadeamento_e_percurso, teste_carga_generica e teste de lista NULL). Resultado: aprovado. 
### lse_percorrer

- Nome e assinatura: `void lse_percorrer(const t_lse *l, t_lse_visitar visitar);`
- Pré-condições: A lista deve ser válida ou NULL. O callback visitar deve ser válido ou NULL.
- Pós-condições: Chama visitar(carga) uma vez para cada nó, do primeiro ao último. Não altera a lista. Se a lista estiver vazia, o callback não é chamado.
- Retorno: Não retorna valor.
- Memória: Não aloca nem libera memória.
- Invariantes: Mantém o tamanho, os nós e a ordem dos elementos da lista.
- Testes: missoes/M03/test_m03.c (teste_lista_vazia e teste_encadeamento_e_percurso). Resultado: aprovado.

### lse_destruir (atualizado na M03)

- Nome e assinatura: `void lse_destruir(t_lse *lista, t_lse_destruir_carga destruir_carga);`
- Pré-condições: A lista deve ser válida ou NULL. 
- Pós-condições: Libera todos os nós e depois a própria lista. Se destruir não for NULL, chama destruir(carga) uma vez para cada carga antes de liberar o nó.
- Retorno: Não retorna valor.
- Memória: Usa free para liberar cada nó e a lista. Guarda o prox antes do free de cada nó. As cargas só são liberadas pelo callback, e quem passa NULL continua responsável por elas.
- Invariantes: Nenhum nó é acessado depois de liberado. O ponteiro original não recebe NULL automaticamente.
- Testes: missoes/M03/test_m03.c (teste_lista_vazia, teste_encadeamento_e_percurso, teste_carga_generica e teste_destruicao_com_callback). Resultado: aprovado. 


## M04 - Inserção no fim, busca e remoção

### lse_inserir_fim

- Nome e assinatura: `int lse_inserir_fim(t_lse *l, void *c);`
- Pré-condições: A lista deve ser válida. Se for NULL, a função falha.
- Pós-condições: Insere um novo nó no final da lista, mantendo a ordem dos elementos e aumentando o tamanho em 1.
- Retorno: 1 em caso de sucesso. 0 se a lista for NULL ou se a alocação falhar.
- Memória: Usa malloc para criar o novo nó. A carga não é copiada e continua pertencendo a quem a criou.
- Invariantes: O tamanho corresponde à quantidade de nós, e o último nó aponta para NULL.
- Testes: `missoes/M04/test_m04.c` (teste_inserir_fim_e_buscar e teste_remover_cabeca_meio_cauda). Resultado: aprovado.

### lse_buscar

- Nome e assinatura: `void *lse_buscar(const t_lse *l, const void *chave, t_comparador comparar);`
- Pré-condições: A lista e o comparador devem ser válidos.
- Pós-condições: Percorre a lista procurando a primeira carga correspondente à chave, sem modificar os elementos.
- Retorno: Ponteiro da carga encontrada ou NULL se não encontrar ou receber argumentos inválidos.
- Memória: Não aloca nem libera memória.
- Invariantes: Mantém o tamanho, os nós e a ordem dos elementos.
- Testes: `missoes/M04/test_m04.c` (teste_inserir_fim_e_buscar, teste_generico_musicas e teste_argumentos_invalidos). Resultado: aprovado.

### lse_remover

- Nome e assinatura: `void *lse_remover(t_lse *l, const void *chave, t_comparador comparar);`
- Pré-condições: A lista e o comparador devem ser válidos.
- Pós-condições: Remove apenas o primeiro nó correspondente à chave e diminui o tamanho em 1. Se não encontrar, mantém a lista.
- Retorno: Ponteiro da carga removida ou NULL se não encontrar ou receber argumentos inválidos.
- Memória: Libera somente o nó removido. A carga continua pertencendo a quem a criou.
- Invariantes: Mantém o encadeamento correto e a ordem dos elementos restantes.
- Testes: `missoes/M04/test_m04.c` (teste_remover_cabeca_meio_cauda, teste_generico_musicas e teste_argumentos_invalidos). Resultado: aprovado.

### lse_remover_inicio

- Nome e assinatura: `void *lse_remover_inicio(t_lse *l);`
- Pré-condições: A lista pode estar vazia. Se for NULL, a função retorna NULL.
- Pós-condições: Remove o primeiro nó da lista e diminui o tamanho em 1. Se estiver vazia, não altera a lista.
- Retorno: Ponteiro da carga removida ou NULL se a lista estiver vazia ou for inválida.
- Memória: Libera somente o primeiro nó, sem liberar a carga.
- Invariantes: Mantém o tamanho correto e o encadeamento dos nós restantes.
- Testes: `missoes/M04/test_m04.c` (teste_remover_inicio e teste_argumentos_invalidos). Resultado: aprovado.

### Cargas NULL

A lista permite inserir cargas NULL, mas isso pode causar uma ambiguidade nas funções de busca e remoção, pois elas também retornam NULL quando não encontram um elemento.

Por isso, nos testes de busca e remoção da M04 não utilizamos cargas NULL.

Uma solução futura seria retornar um código indicando se a operação deu certo e usar um ponteiro de saída para devolver a carga. Assim seria possível diferenciar uma carga NULL de um elemento não encontrado.

## M05 - Inserção ordenada

### lse_inserir_ordenado

- Nome e assinatura: int lse_inserir_ordenado(t_lse *l, void *c, t_comparador cmp);
- Pré-condições: A lista e o comparador devem ser válidos. A lista já deve estar ordenada pelo mesmo critério do comparador, pois a função não corrige uma lista desordenada. Como o comparador recebe a carga, ela não deve ser NULL se o comparador acessar seu conteúdo.
- Pós-condições: Insere um novo nó antes do primeiro elemento maior que a nova carga, ou no final se não houver nenhum. Se existirem elementos iguais, o novo entra depois deles (estabilidade). O tamanho aumenta em 1 e a lista continua ordenada.
- Retorno: 1 se a inserção for concluída. 0 se a lista ou o comparador forem NULL ou se a alocação do nó falhar. Nesses casos a lista não é alterada.
- Memória: Aloca somente o nó (t_elem), que é liberado por lse_destruir, lse_remover ou lse_remover_inicio. A carga não é copiada nem liberada.
- Comparação: O comparador é chamado como cmp(carga_existente, carga_nova), com duas cargas (na busca da M04 o segundo argumento é uma chave). O resultado é negativo, zero ou positivo. A ordem crescente ou decrescente é definida pelo comparador: para decrescente, usa-se um comparador que chama o original com os argumentos trocados.
- Invariantes: tamanho aumenta exatamente 1 após sucesso. inicio aponta para o primeiro nó ou NULL se a lista estiver vazia. Todos os nós continuam alcançáveis, sem ciclo, e o último nó aponta para NULL.
- Complexidade: Tempo O(n) no pior caso (inserção no final, que percorre toda a lista) e O(1) no melhor caso (inserção no início). Espaço extra O(1), além do nó alocado.
- Testes: `missoes/M05/test_m05.c` (`teste_vazia_inicio_meio_fim`, `teste_duplicados_estaveis` e `teste_invalido_e_reinsercao`). Foram verificados lista vazia, inserções no início, meio e fim, estabilidade dos empates, tamanho, argumentos inválidos (lista NULL e comparador NULL), preservação da lista após falhas e inserção válida posterior. Resultado: `M05: todos os testes passaram.`

## M06 - Pilha

A pilha é um TAD opaco (`struct pilha { t_lse *lista; }`, definido só em `src/pilha.c`) construído por composição: cada operação delega para a interface pública da lista. O topo da pilha é o primeiro elemento da lista. A pilha não copia cargas. Nesta missão usamos cargas não nulas, pois NULL como carga se confundiria com o retorno de pilha vazia.

### pilha_criar

- Nome e assinatura: `t_pilha *pilha_criar(void);`
- Pré-condições: Nenhuma.
- Pós-condições: Cria uma pilha vazia, com a sua lista (lse_criar) também vazia.
- Retorno: Ponteiro da nova pilha ou NULL se alguma alocação falhar.
- Memória: Aloca o objeto pilha e a lista. Se a criação da lista falhar, libera o objeto pilha já alocado antes de retornar NULL (sem vazamento parcial). A pilha deve ser liberada depois com pilha_destruir.
- Invariantes: A pilha criada está vazia e tem uma lista própria, não compartilhada com outra pilha.
- Complexidade: O(1).
- Testes: `missoes/M06/test_m06.c` (`lifo` e `independentes`). Resultado: aprovado.

### pilha_empilhar

- Nome e assinatura: `int pilha_empilhar(t_pilha *pilha, void *carga);`
- Pré-condições: A pilha deve ser válida. A carga deve ser não nula.
- Pós-condições: A carga passa a ser o topo (delegação para lse_inserir_inicio). O tamanho aumenta em 1 e os elementos anteriores continuam na mesma ordem.
- Retorno: 1 em sucesso. 0 se a pilha for NULL ou se a alocação do nó falhar, e nesse caso a pilha não é alterada.
- Memória: A lista aloca um nó. A carga não é copiada e continua pertencendo a quem a criou.
- Invariantes: O último empilhado é sempre o topo (LIFO).
- Complexidade: O(1), pois lse_inserir_inicio é O(1).
- Testes: `missoes/M06/test_m06.c` (`lifo`, `invalidos` e `teste_intercalacao`). Resultado: aprovado.

### pilha_desempilhar

- Nome e assinatura: `void *pilha_desempilhar(t_pilha *pilha);`
- Pré-condições: A pilha pode estar vazia. Se for NULL, a função retorna NULL.
- Pós-condições: Remove o topo (delegação para lse_remover_inicio) e o tamanho diminui em 1. Se estava vazia, não altera nada.
- Retorno: A carga que estava no topo, ou NULL se a pilha estiver vazia ou for inválida.
- Memória: Libera somente o nó da lista. A carga não é liberada e passa a ser responsabilidade de quem recebeu o retorno.
- Invariantes: Os demais elementos continuam na mesma ordem e o novo topo é o elemento empilhado antes do removido.
- Complexidade: O(1), pois lse_remover_inicio é O(1).
- Testes: `missoes/M06/test_m06.c` (`lifo`, `propriedade`, `invalidos` e `teste_intercalacao`). Resultado: aprovado.

### pilha_topo

- Nome e assinatura: `void *pilha_topo(const t_pilha *pilha);`
- Pré-condições: A pilha pode estar vazia. Se for NULL, a função retorna NULL.
- Pós-condições: Não altera a pilha (delegação para lse_primeiro).
- Retorno: A carga do topo, ou NULL se a pilha estiver vazia ou for inválida.
- Memória: Não aloca nem libera memória.
- Invariantes: Chamadas repetidas devolvem a mesma carga, pois a consulta não remove nada.
- Complexidade: O(1).
- Testes: `missoes/M06/test_m06.c` (`lifo`, `independentes`, `invalidos` e `teste_intercalacao`). Resultado: aprovado.

### pilha_destruir

- Nome e assinatura: `void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *));`
- Pré-condições: A pilha pode ter elementos ou estar vazia. Se for NULL, a função não faz nada.
- Pós-condições: Libera a lista (lse_destruir, repassando o callback) e depois o objeto pilha. Depois da chamada, o ponteiro da pilha não deve mais ser usado.
- Retorno: Não retorna valor.
- Memória: Com callback NULL, libera só os nós, a lista e a pilha, e as cargas continuam intactas (referências emprestadas, como as músicas da biblioteca no histórico). Com callback, ele é chamado uma vez por carga (pilha que possui as cargas, com propriedade exclusiva de cada uma).
- Invariantes: Nenhum nó ou carga é acessado depois de liberado.
- Complexidade: O(n), desconsiderando o custo do callback.
- Testes: `missoes/M06/test_m06.c` (`propriedade` e `invalidos`). Resultado: aprovado.

## M07 - Histórico e navegação

O player  (struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; }, definido só em src/player.c), construído por composição com duas pilhas independentes da M06. Ele usa apenas a interface pública de pilha.h. As músicas pertencem à biblioteca (ou ao chamador, nos testes): o player guarda só referências e nunca as libera. As pilhas nunca guardam NULL. Invariante geral: se não há música atual, as duas pilhas estão vazias.

### player_criar

- Nome e assinatura: `t_player *player_criar(void);`
- Pré-condições: Nenhuma.
- Pós-condições: Cria um player sem música atual e com as duas pilhas vazias.
- Retorno: Ponteiro do novo player ou NULL se alguma alocação falhar.
- Memória: Aloca o player e as duas pilhas. Se uma alocação falhar, libera tudo o que já tinha sido alocado antes de retornar NULL. Deve ser liberado depois com player_destruir.
- Invariantes: atual é NULL, histórico e avanço estão vazios e são pilhas diferentes.
- Complexidade: O(1).
- Testes:`missoes/M07/test_m07.c` (`navegacao`, `invalidos`). Verificamos a criação do player vazio, a criação de duas instâncias independentes e a destruição de um player vazio. Resultado: aprovado.

### player_reproduzir

- Nome e assinatura: `int player_reproduzir(t_player *p, t_musica *m);`
- Pré-condições: O player e a música devem ser válidos (não NULL).
- Pós-condições: Se não havia música atual, m passa a ser a atual (sem empilhar NULL). Se m é a mesma referência da atual, não altera nada, e o avanço é preservado. Se havia outra música atual, ela é empilhada no histórico, m passa a ser a atual e o avanço é esvaziado.
- Retorno: 1 em sucesso. 0 se o player ou a música forem NULL, ou se não for possível empilhar a atual no histórico, e nesse caso o estado anterior continua intacto.
- Memória: Empilhar aloca um nó. Esvaziar o avanço só libera nós. As músicas não são liberadas.
- Invariantes: A atual só é trocada depois de a anterior ser empilhada com sucesso. O avanço só é esvaziado depois disso.
- Complexidade: O(1) quando o avanço está vazio ou a música é a mesma da atual. O(k) quando há avanço, sendo k o tamanho do avanço, porque ele é esvaziado.
- Testes: `missoes/M07/test_m07.c` (`navegacao`, `repeticao_no_historico`, `invalidos`). Verificamos a primeira reprodução, a troca de músicas, a seleção da mesma referência, a preservação do avanço e o tratamento de música NULL. Resultado: aprovado.

### player_anterior

- Nome e assinatura: `int player_anterior(t_player *p);`
- Pré-condições: O player deve ser válido.
- Pós-condições: Se o histórico não está vazio, a atual vai para o avanço e a música do topo do histórico passa a ser a atual. Se o histórico está vazio, nada é alterado.
- Retorno: 1 se voltou para a música anterior. 0 se o histórico estiver vazio, se o player for NULL ou se não for possível empilhar no avanço (estado intacto).
- Memória: Empilhar no avanço aloca um nó. Desempilhar do histórico libera um nó. As músicas não são liberadas.
- Invariantes: Consulta o topo do histórico antes de remover, e só remove depois de empilhar com sucesso no avanço.
- Complexidade: O(1).
- Testes:`missoes/M07/test_m07.c` (`navegacao`, `repeticao_no_historico`, `invalidos`). Verificamos o retorno ao histórico, os limites da pilha e a preservação do estado quando não existem músicas anteriores. Resultado: aprovado.

### player_avancar

- Nome e assinatura: `int player_avancar(t_player *p);`
- Pré-condições: O player deve ser válido.
- Pós-condições: Operação simétrica a player_anterior, usando o avanço como origem e o histórico como destino: a atual vai para o histórico e a música do topo do avanço passa a ser a atual. Se o avanço está vazio, nada é alterado.
- Retorno: 1 se avançou. 0 se o avanço estiver vazio, se o player for NULL ou se não for possível empilhar no histórico (estado intacto).
- Memória: Igual a player_anterior, com os papéis das pilhas trocados.
- Invariantes: Os mesmos de player_anterior.
- Complexidade: O(1).
- Testes: `missoes/M07/test_m07.c` (`navegacao`, `invalidos`). Verificamos o avanço, a pilha vazia e a limpeza do avanço ao selecionar outra música. Resultado: aprovado.

### player_atual

- Nome e assinatura: `t_musica *player_atual(const t_player *p);`
- Pré-condições: O player pode ser NULL.
- Pós-condições: Não altera o player.
- Retorno: A referência da música atual, ou NULL se não houver música ou se o player for NULL.
- Memória: Não aloca nem libera memória.
- Invariantes: Mantém o estado do player.
- Complexidade: O(1).
- Testes: `missoes/M07/test_m07.c` (`navegacao`, `independentes`, `invalidos`). Verificamos a consulta da música atual, o retorno NULL e a independência entre players. Resultado: aprovado. 

### player_destruir

- Nome e assinatura: void player_destruir(t_player *p);
- Pré-condições: O player pode ser NULL, e nesse caso a função não faz nada.
- Pós-condições: Libera as duas pilhas e o player. Depois da chamada, o ponteiro não deve mais ser usado.
- Retorno: Não retorna valor.
- Memória: Destrói as pilhas com callback NULL, então as músicas nunca são liberadas, e continuam válidas depois da destruição.
- Invariantes: Nenhuma música referenciada é alterada ou liberada.
- Complexidade: O(h + k), sendo h o tamanho do histórico e k o do avanço.
- Testes: `missoes/M07/test_m07.c` (`navegacao`, `independentes`, `invalidos`, `repeticao_no_historico`). Verificamos a destruição dos players e que as músicas continuam válidas depois da destruição. Resultado: aprovado.

## M08 - Fila

A fila é um TAD opaco (`struct fila { t_lse *lista; }`, definido só em `src/fila.c`) construído por composição: cada operação delega para a interface pública da lista. A frente da fila é o primeiro elemento da lista e a inserção é feita no final. A fila não copia cargas. Seguindo a política da lista, usamos cargas não nulas, pois NULL como carga se confundiria com o retorno de fila vazia.

### fila_criar

- Nome e assinatura: `t_fila *fila_criar(void);`
- Pré-condições: Nenhuma.
- Pós-condições: Cria uma fila vazia, com a sua lista (lse_criar) também vazia.
- Retorno: Ponteiro da nova fila ou NULL se alguma alocação falhar.
- Memória: Aloca o objeto fila e a lista. Se a criação da lista falhar, libera o objeto fila já alocado antes de retornar NULL (sem vazamento parcial). A fila deve ser liberada depois com fila_destruir.
- Invariantes: A fila criada está vazia e tem uma lista própria, não compartilhada com outra fila.
- Complexidade: O(1).
- Testes: `missoes/M08/test_m08.c` (`fifo` e `propriedade`). Resultado: aprovado.

### fila_enfileirar

- Nome e assinatura: `int fila_enfileirar(t_fila *fila, void *carga);`
- Pré-condições: A fila deve ser válida. A carga deve ser não nula.
- Pós-condições: A carga passa a ser o último elemento da fila (delegação para lse_inserir_fim). O tamanho aumenta em 1 e os elementos anteriores continuam na mesma ordem.
- Retorno: 1 em sucesso. 0 se a fila for NULL ou se a alocação do nó falhar, e nesse caso a fila não é alterada.
- Memória: A lista aloca um nó. A carga não é copiada e continua pertencendo a quem a criou.
- Invariantes: O primeiro enfileirado é sempre o primeiro a sair (FIFO).
- Complexidade: O(1), pois lse_inserir_fim usa o ponteiro fim. Antes da otimização da lista era O(n).
- Testes: `missoes/M08/test_m08.c` (`fifo` e `propriedade`). Resultado: aprovado.

### fila_desenfileirar

- Nome e assinatura: `void *fila_desenfileirar(t_fila *fila);`
- Pré-condições: A fila pode estar vazia. Se for NULL, a função retorna NULL.
- Pós-condições: Remove o elemento da frente (delegação para lse_remover_inicio) e o tamanho diminui em 1. Se estava vazia, não altera nada.
- Retorno: A carga que estava na frente, ou NULL se a fila estiver vazia ou for inválida.
- Memória: Libera somente o nó da lista. A carga não é liberada e passa a ser responsabilidade de quem recebeu o retorno.
- Invariantes: Os demais elementos continuam na mesma ordem e a nova frente é o elemento enfileirado logo depois do removido.
- Complexidade: O(1).
- Testes: `missoes/M08/test_m08.c` (`fifo` e `propriedade`). Resultado: aprovado.

### fila_frente

- Nome e assinatura: `void *fila_frente(const t_fila *fila);`
- Pré-condições: A fila pode estar vazia. Se for NULL, a função retorna NULL.
- Pós-condições: Não altera a fila (delegação para lse_primeiro).
- Retorno: A carga da frente, ou NULL se a fila estiver vazia ou for inválida.
- Memória: Não aloca nem libera memória.
- Invariantes: Chamadas repetidas devolvem a mesma carga, pois a consulta não remove nada.
- Complexidade: O(1).
- Testes: `missoes/M08/test_m08.c` (`fifo`). Resultado: aprovado.

### fila_destruir

- Nome e assinatura: `void fila_destruir(t_fila *fila, void (*destruir_carga)(void *));`
- Pré-condições: A fila pode ter elementos ou estar vazia. Se for NULL, a função não faz nada.
- Pós-condições: Libera a lista (lse_destruir, repassando o callback) e depois o objeto fila. Depois da chamada, o ponteiro da fila não deve mais ser usado.
- Retorno: Não retorna valor.
- Memória: Com callback NULL, libera só os nós, a lista e a fila, e as cargas continuam intactas. Com callback, ele é chamado uma vez por carga que ainda estiver na fila.
- Invariantes: Nenhum nó ou carga é acessado depois de liberado.
- Complexidade: O(n), desconsiderando o custo do callback.
- Testes: `missoes/M08/test_m08.c` (`fifo` e `propriedade`). Resultado: aprovado.

### lse_inserir_fim (atualizado na M08)

- Nome e assinatura: `int lse_inserir_fim(t_lse *l, void *c);`
- Contrato: Pré-condições, pós-condições, retorno e memória continuam os mesmos da M04.
- Complexidade: O(1). Antes da M08 era O(n), porque a função percorria a lista até o último nó. Agora liga o novo nó diretamente ao último, usando o ponteiro fim.
- Testes: `missoes/M08/test_m08.c` (`lista_mista`). Resultado: aprovado.

### Invariantes da lista com o ponteiro fim (M08)

- Lista vazia: inicio é NULL, fim é NULL e tamanho é 0.
- Lista não vazia: inicio e fim não são nulos, fim é alcançável a partir de inicio, fim->prox é NULL e o número de nós é igual a tamanho.
- Lista com um nó: inicio é igual a fim.
- Mantêm esses invariantes: lse_criar, lse_inserir_inicio, lse_inserir_fim, lse_inserir_ordenado (inclusive no final e em empates), lse_remover_inicio e lse_remover. A lse_destruir libera todos os nós e a lista.
- Falhas de alocação não alteram a lista.
- Os contratos anteriores da lista não foram modificados.
- Testes: `missoes/M08/test_m08.c` (`lista_mista`). Resultado: aprovado.
## M09

### player_enfileirar

- Nome e assinatura: `int player_enfileirar(t_player *p, t_musica *m);`
- Pré-condições: Player e música válidos, música pertencente à biblioteca.
- Pós-condições: Acrescenta a referência no fim da fila. Não altera atual nem pilhas.
- Retorno: 1 no sucesso, 0 em erro ou NULL.
- Memória: Aloca um nó, não copia nem libera a música.
- Invariantes: FIFO, duplicatas permitidas, sem NULL. Falha não altera o estado.
- Complexidade: O(1).
- Testes: integracao e limites da M09. Aprovados.

### player_proxima

- Nome e assinatura: `t_musica *player_proxima(const t_player *p);`
- Pré-condições: Aceita fila vazia ou player NULL.
- Pós-condições: Consulta sem retirar.
- Retorno: Referência da frente ou NULL.
- Memória: Não aloca nem libera.
- Invariantes: Não altera o estado.
- Complexidade: O(1).
- Testes: integracao e limites. Aprovados.

### player_proximo

- Nome e assinatura: `int player_proximo(t_player *p);`
- Pré-condições: Aceita player NULL ou fila vazia.
- Pós-condições: Reproduz a frente e retira exatamente uma entrada no sucesso. Se for a atual, não muda as pilhas. Se for diferente, segue o contrato de player_reproduzir.
- Retorno: 1 no sucesso, 0 em erro.
- Memória: Pode alocar nó no histórico, libera nós do avanço e da frente da fila, nunca músicas.
- Invariantes: Em falha, preserva fila e estado anterior. Não empilha NULL.
- Complexidade: O(k+1), k entradas do avanço a limpar.
- Testes: integracao e limites. Aprovados. Falha de alocação conferida por revisão.

### Contratos anteriores atualizados

- player_criar: cria também a fila vazia. Se falhar, libera todos os recursos já alocados. O(1).
- player_destruir: libera fila e pilhas com callback NULL, nunca as músicas. O(h+a+q+1).
- player_reproduzir, player_anterior e player_avancar: mantêm os contratos anteriores e não consomem a fila.
- player_atual: permanece sem alteração.

## M10

### biblioteca_salvar

- Nome e assinatura: `int biblioteca_salvar(const t_lse *biblioteca, const char *caminho);`
- Pré-condições: Lista de músicas válidas, caminho não vazio. NULL é rejeitado.
- Pós-condições: Grava os registros na ordem da lista sem alterar as músicas. Registro inválido não trunca o arquivo existente.
- Retorno: 1 se escrita e fechamento tiverem sucesso, 0 em erro.
- Memória: Não aloca músicas nem nós. Fecha o arquivo aberto.
- Invariantes: Campos separados por ponto e vírgula, textos de 1 a 79 bytes sem delimitadores ou quebras, duração não negativa. Contexto privado sequencial. Erro de E/S pode deixar arquivo parcial.
- Complexidade: O(n) de tempo e O(1) de memória auxiliar.
- Testes: Lista vazia, ida e volta, duplicatas, argumentos inválidos e preservação do arquivo. Aprovados no Linux e no Windows.

### biblioteca_carregar

- Nome e assinatura: `t_lse *biblioteca_carregar(const char *caminho);`
- Pré-condições: Caminho não vazio. NULL é rejeitado.
- Pós-condições: Retorna nova lista com os campos e a ordem preservados, inclusive duplicatas. Arquivo vazio gera lista vazia.
- Retorno: Lista proprietária das músicas ou NULL em qualquer erro.
- Memória: Aloca lista, nós e músicas. Em erro fecha o arquivo e libera a lista parcial e a música não inserida, se houver.
- Invariantes: Quatro campos, inteiros decimais no intervalo de int, id pode ser negativo, duração não negativa, textos de 1 a 79 bytes. Aceita LF, CRLF e última linha sem quebra. Rejeita NUL, campos inválidos e linhas longas, sem truncar.
- Complexidade: O(n) de tempo e O(1) de memória auxiliar além da lista O(n).
- Testes: Teste incremental e teste_limites. Aprovados no Linux e no Windows.

## M11

### miniplayer_exibir_apresentacao

- Nome e assinatura: `void miniplayer_exibir_apresentacao(void);`
- Pré-condições: Entrada e saída padrão disponíveis. Para salvar, a pasta data deve existir e permitir escrita.
- Pós-condições: Executa o menu até sair ou terminar a entrada. Libera player e biblioteca ao encerrar.
- Retorno: Não possui retorno.
- Memória: A biblioteca possui as músicas; o player apenas guarda referências. Se a inserção falhar, libera a música não inserida.
- Invariantes: IDs repetidos são permitidos e selecionados pela ocorrência positiva na ordem da lista. Não há exclusão de músicas pelo menu. Entradas inválidas são recusadas.
- Complexidade: Cadastro O(1), busca e listagem O(n). As operações do player e da persistência mantêm os contratos anteriores.
- Testes: Cenário manual de integração, regressão e teste próprio da M11.

### Carregamento pelo menu

- Pré-condições: Biblioteca e player existentes; arquivo no formato M10 para sucesso.
- Pós-condições: No sucesso, substitui a biblioteca e inicia player vazio. Na falha, mantém a sessão anterior.
- Memória: Prepara ambos os novos objetos antes da troca. Destrói o player antes da biblioteca antiga. Se a criação do novo player falhar, libera a nova biblioteca.
- Invariantes: Ordem e duplicatas preservadas; não persiste atual, histórico, avanço ou fila.
- Testes: Duas execuções e arquivo inválido durante sessão ativa. Falhas de alocação revisadas no código, não injetadas.
