#include "pilha.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

/* A pilha utiliza uma LSE para guardar os elementos.
   O primeiro elemento da lista representa o topo */
struct pilha { t_lse *lista; };

/* Cria uma pilha e inicializa sua lista.
   Se alguma alocacao falhar, libera o que ja foi alocado */
t_pilha *pilha_criar(void) {
    t_pilha *p = malloc(sizeof *p);
    if (p == NULL) {
        return NULL;
    }
    p->lista = lse_criar();
    if (p->lista == NULL) {
        free(p);
        return NULL;
    }
    return p;
}

/* Adiciona uma carga no topo da pilha.
   Retorna 1 se conseguir inserir ou 0 em caso de falha.*/
int pilha_empilhar(t_pilha *p, void *c) {
    if (p == NULL) {
        return 0;
    }
    return lse_inserir_inicio(p->lista, c);
}

/* Retira o elemento do topo e devolve sua carga.
   A carga nao e liberada, apenas o no da lista.*/
void *pilha_desempilhar(t_pilha *p) {
    if (p == NULL) {
        return NULL;
    }
    return lse_remover_inicio(p->lista);
}

/* Retorna a carga que esta no topo, sem remove-la */
void *pilha_topo(const t_pilha *p) {
    if (p == NULL) {
        return NULL;
    }
    return lse_primeiro(p->lista);
}

/*Libera a pilha e sua lista.
   Se houver um callback, ele sera usado para liberar as cargas.
   Sem callback, as cargas continuam intactas. */
void pilha_destruir(t_pilha *p, void (*destruir_carga)(void *)) {
    if (p == NULL) {
        return;
    }
    lse_destruir(p->lista, destruir_carga);
    free(p);
}
