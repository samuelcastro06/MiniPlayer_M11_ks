#include <stdio.h>
#include <assert.h>
#include "lse.h"
#include "player.h"

static int comparar_id(const void *carga, const void *chave) {
    const t_musica *m = carga;
    int id = *(const int *)chave;
    return (m->id > id) - (m->id < id);
}

int main(void) {
    t_lse *biblioteca = lse_criar();
    t_player *p = player_criar();
    assert(biblioteca && p);
    for (int i = 1; i <= 3; i++) {
        t_musica *m = musica_criar(i, i == 1 ? "A" : i == 2 ? "B" : "C", "Artista", 120);
        assert(m);
        assert(lse_inserir_fim(biblioteca, m));
    }
    int id = 1;
    t_musica *a = lse_buscar(biblioteca, &id, comparar_id);
    id = 2;
    t_musica *b = lse_buscar(biblioteca, &id, comparar_id);
    id = 3;
    t_musica *c = lse_buscar(biblioteca, &id, comparar_id);
    assert(a && b && c);
    assert(player_reproduzir(p, a));
    printf("Reproduzir: %s\n", player_atual(p)->titulo);
    assert(player_enfileirar(p, b) && player_enfileirar(p, c));
    printf("Frente: %s\n", player_proxima(p)->titulo);
    assert(player_proximo(p));
    printf("Proximo: %s\n", player_atual(p)->titulo);
    assert(player_anterior(p));
    printf("Anterior: %s; fila: %s\n", player_atual(p)->titulo, player_proxima(p)->titulo);
    assert(player_proximo(p));
    printf("Proximo: %s\n", player_atual(p)->titulo);
    assert(player_avancar(p) == 0 && player_proxima(p) == NULL);
    puts("Avanco e fila vazios.");
    player_destruir(p);
    lse_destruir(biblioteca, musica_destruir);
    return 0;
}
