#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif

int main(void) {
    /* Um registro valido seguido de outro invalido. */
    FILE *arquivo = fopen("build/m11_proprio/data/biblioteca.txt", "w");
    assert(arquivo);
    assert(fputs("9;Valida;Artista;100\nlinha invalida\n", arquivo) >= 0);
    assert(fclose(arquivo) == 0);

    /* Cadastra A, B e C e tenta carregar com a sessao ativa. */
    arquivo = fopen("build/m11_proprio/entrada.txt", "w");
    assert(arquivo);
    assert(fputs("1\n1\nA\nArtista A\n180\n"
                 "1\n2\nB\nArtista B\n200\n"
                 "1\n3\nC\nArtista C\n240\n"
                 "4\n1\n1\n6\n2\n1\n6\n3\n1\n"
                 "12\n5\n7\n8\n7\n2\n0\n", arquivo) >= 0);
    assert(fclose(arquivo) == 0);

    /* Executa o menu em uma pasta isolada, sem alterar a biblioteca real. */
#ifdef _WIN32
    assert(system("cd build\\m11_proprio && ..\\miniplayer.exe < entrada.txt > saida.txt") == 0);
#else
    assert(system("cd build/m11_proprio && ../miniplayer < entrada.txt > saida.txt") == 0);
#endif

    char saida[16384];
    arquivo = fopen("build/m11_proprio/saida.txt", "r");
    assert(arquivo);
    size_t tamanho = fread(saida, 1, sizeof saida - 1, arquivo);
    assert(!ferror(arquivo) && feof(arquivo));
    saida[tamanho] = '\0';
    assert(fclose(arquivo) == 0);

    const char *esperado[] = {
        "Opcao: Falha ao carregar. Sessao mantida.",
        "Opcao: 1; A; Artista A; 180 s",
        "Opcao: 2; B; Artista B; 200 s",
        "Opcao: 2; B; Artista B; 200 s",
        "Opcao: 3; C; Artista C; 240 s",
        "Opcao: 1; A; Artista A; 180 s\n2; B; Artista B; 200 s\n3; C; Artista C; 240 s"
    };
    char *posicao = saida;
    for (size_t i = 0; i < sizeof esperado / sizeof esperado[0]; i++) {
        posicao = strstr(posicao, esperado[i]);
        assert(posicao);
        posicao += strlen(esperado[i]);
    }
    assert(remove("build/m11_proprio/data/biblioteca.txt") == 0);
    assert(remove("build/m11_proprio/entrada.txt") == 0);
    assert(remove("build/m11_proprio/saida.txt") == 0);
    puts("M11: teste proprio aprovado (sessao preservada)");
    return 0;
}
