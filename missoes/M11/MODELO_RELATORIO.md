# Evidências M11
Dupla: Kauã e Samuel | Commit: pendente | Ambiente: Windows (PowerShell/MinGW GCC) e Linux (GCC)

| Caso/comando | Esperado | Obtido | Status | Evidência |
|---|---|---|---|---|
| make test | aprovação | test_musica: OK | Aprovado | Windows e Linux |
| make test_missoes | aprovação | M02–M11 e teste próprio passaram | Aprovado | Windows e Linux |
| make test_m11 | aprovação | M11: integracao aprovada | Aprovado | Windows e Linux (via regressão) |
| make test_m11_san | sem diagnósticos | M11: integracao aprovada; sem diagnósticos | Aprovado | Linux, ASan e UBSan |
| duas execuções | biblioteca recuperada | A, B, C na ordem original; player vazio | Aprovado | Windows, opções 11, 0, nova execução, 12 e 2 |
| arquivo inválido | sessão preservada | Atual A, próxima B, consumo de B, próxima C e biblioteca intacta | Aprovado | Teste automatizado e menu Windows, opções 12, 5, 7, 8, 7, 2, 11 e 0 |
| teste próprio | rejeitar arquivo parcialmente inválido sem perder sessão | M11: teste proprio aprovado (sessao preservada) | Aprovado | make test_m11_proprio (Windows: mingw32-make) |
| próximo | B | B | Aprovado | Menu Windows, opção 8 |
| anterior; avançar | A; B | A; B | Aprovado | Menu Windows, opções 9 e 10 |
| anterior; próximo; avançar | A; C; falha | A; C; Nao foi possivel avancar. | Aprovado | Menu Windows |

## Validação final (07/12)
No Windows, após a revisão de estilo, `mingw32-make -B`, `mingw32-make test` e `mingw32-make test_missoes` passaram sem erros ou avisos. A regressão incluiu M02–M11 e o teste próprio.

| Caso | Esperado | Obtido | Status |
|---|---|---|---|
| Carregar arquivo inválido (12) | Recusar sem perder sessão | Falha ao carregar. Sessao mantida. | Aprovado |
| Consultar atual (5) | A | A | Aprovado |
| Consultar próxima (7) | B | B | Aprovado |
| Próximo (8) | B | B | Aprovado |
| Consultar próxima (7) | C | C | Aprovado |
| Listar (2) | A, B, C | A, B, C com campos originais | Aprovado |
| Salvar (11) e sair (0) | Sucesso | Biblioteca salva; retorno ao PowerShell | Aprovado |

Reexecução dos sanitizadores no Linux (código de saída 0):
```text
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined -fno-omit-frame-pointer missoes/M11/test_m11.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c  -o build/test_m11_san
ASAN_OPTIONS=detect_leaks=1 ./build/test_m11_san
M11: integracao aprovada
```

## Defeitos e correções
- O Makefile inicial não ligava todos os módulos. A aplicação passou a incluir música, player e persistência.
- A consulta ao arquivo na raiz do projeto falhou; o caminho correto é `data/biblioteca.txt`. Não foi necessário corrigir o código por isso.
- Revisamos comentários e nomes locais do código M11, sem mudar a lógica. Recompilamos e executamos a regressão e os sanitizadores no Linux, sem erros ou avisos.

## Limitações e pendências
- Reprodução simulada; apenas a biblioteca é persistida. Não há exclusão pelo menu.
- Sanitizadores cobrem o teste oficial, não todos os caminhos do menu. Falhas de alocação e escrita tardia não foram injetadas.
- Faltam o ensaio da dupla e o commit final (registrar o hash após o commit).
- Os comandos no Windows foram executados com `mingw32-make`.

## Roteiro de demonstração M12
1. Apresentar a arquitetura e explicar que a biblioteca possui as músicas e o player empresta referências.
2. Cadastrar A, B e C; reproduzir A; enfileirar B e C; próximo, anterior, consultar próxima, avançar, anterior, próximo e avanço inválido.
3. Salvar, encerrar, abrir novamente e carregar; conferir campos, ordem e sessão vazia.
4. Mostrar os testes oficiais, regressão, teste próprio e sanitizadores.
5. Ambos explicam uma decisão técnica: troca segura da sessão e destruição do player antes da biblioteca.
