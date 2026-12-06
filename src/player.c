#include "player.h"
#include "pilha.h"
#include "fila.h"
#include <stddef.h>
#include <stdlib.h>

struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
    t_fila *fila;
};

t_player *player_criar(void) {
    t_player *p = malloc(sizeof *p);
    if (p == NULL) {
        return NULL;
    }
    p->atual = NULL;
    p->historico = pilha_criar();
    if (p->historico == NULL) {
        free(p);
        return NULL;
    }
    p->avanco = pilha_criar();
    if (p->avanco == NULL) {
        pilha_destruir(p->historico, NULL);
        free(p);
        return NULL;
    }
    p->fila = fila_criar();
    if (p->fila == NULL) {
        pilha_destruir(p->historico, NULL);
        pilha_destruir(p->avanco, NULL);
        free(p);
        return NULL;
    }
    return p;
}

int player_reproduzir(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) {
        return 0;
    }
    if (p->atual == m) {
        return 1;
    }
    if (p->atual != NULL) {
        if (pilha_empilhar(p->historico, p->atual) == 0) {
            return 0;
        }
        while (pilha_desempilhar(p->avanco) != NULL) {
        }
    }
    p->atual = m;
    return 1;
}


int player_anterior(t_player *p) {
    if (p == NULL) {
        return 0;
    }
    t_musica *anterior = pilha_topo(p->historico);
    if (anterior == NULL) {
        return 0;
    }
    if (pilha_empilhar(p->avanco, p->atual) == 0) {
        return 0;
    }
    pilha_desempilhar(p->historico);
    p->atual = anterior;
    return 1;
}


int player_avancar(t_player *p) {
    if (p == NULL) {
        return 0;
    }
    t_musica *proxima = pilha_topo(p->avanco);
    if (proxima == NULL) {
        return 0;
    }
    if (pilha_empilhar(p->historico, p->atual) == 0) {
        return 0;
    }
    pilha_desempilhar(p->avanco);
    p->atual = proxima;
    return 1;
}


t_musica *player_atual(const t_player *p) {
    if (p == NULL) {
        return NULL;
    }
    return p->atual;
}


int player_enfileirar(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) {
        return 0;
    }
    return fila_enfileirar(p->fila, m);
}


t_musica *player_proxima(const t_player *p) {
    if (p == NULL) {
        return NULL;
    }
    return fila_frente(p->fila);
}


int player_proximo(t_player *p) {
    t_musica *proxima = player_proxima(p);
    if (proxima == NULL) {
        return 0;
    }
    if (player_reproduzir(p, proxima) == 0) {
        return 0;
    }
    fila_desenfileirar(p->fila);
    return 1;
}


void player_destruir(t_player *p) {
    if (p == NULL) {
        return;
    }
    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    fila_destruir(p->fila, NULL);
    free(p);
}
