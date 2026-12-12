#include <stdio.h>
#include <string.h>
#include "persistencia.h"
#include "musica.h"
#include "player.h"

#define ARQ "data/biblioteca.txt"

static void mostrar(void *carga) {
    t_musica *m = carga;
    printf("%d;%s;%s;%d\n", m->id, m->titulo, m->artista, m->duracao);
}

static int trocar(t_lse **biblioteca, t_player **player) {
    t_lse *nova = biblioteca_carregar(ARQ);
    if (nova == NULL)
        return 0;
    t_player *novo = player_criar();
    if (novo == NULL) {
        lse_destruir(nova, musica_destruir);
        return 0;
    }
    player_destruir(*player);
    lse_destruir(*biblioteca, musica_destruir);
    *biblioteca = nova;
    *player = novo;
    return 1;
}

static int adicionar(t_lse *lista, int id, const char *titulo, const char *artista, int duracao) {
    t_musica *m = musica_criar(id, titulo, artista, duracao);
    if (m == NULL)
        return 0;
    if (!lse_inserir_fim(lista, m)) {
        musica_destruir(m);
        return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    if (argc != 2 || (strcmp(argv[1], "salvar") && strcmp(argv[1], "carregar"))) {
        puts("Use salvar ou carregar.");
        return 1;
    }
    t_lse *biblioteca = lse_criar();
    t_player *player = player_criar();
    int ok = biblioteca != NULL && player != NULL;
    if (ok && strcmp(argv[1], "salvar") == 0) {
        ok = adicionar(biblioteca, 1, "Aquarela", "Toquinho", 240) &&
             adicionar(biblioteca, 2, "Asa Branca", "Luiz Gonzaga", 180);
    } else if (ok) {
        ok = trocar(&biblioteca, &player);
    }
    if (ok) {
        lse_percorrer(biblioteca, mostrar);
        ok = biblioteca_salvar(biblioteca, ARQ);
    }
    if (!ok)
        puts("Erro na biblioteca.");
    else puts("Biblioteca salva.");
    player_destruir(player);
    lse_destruir(biblioteca, musica_destruir);
    return !ok;
}
