
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>

/* Representacao interna da lista.
   Os nos ficam somente neste arquivo. */
typedef struct elem {
    void *carga;
    struct elem *prox;
} t_elem;

/* Cria um novo no para guardar uma carga.
   Recebe o ponteiro da carga e retorna o novo no.
   Se a alocacao falhar, retorna NULL.
   A funcao aloca somente o no, sem copiar a carga. */
t_elem *criar_elem_lse(void *c) {
    t_elem *novo = malloc(sizeof(t_elem));
    if (novo == NULL) {
        return NULL;
    }
    novo->carga = c;
    novo->prox = NULL;
    return novo;
}

struct lse {
    t_elem *inicio;
    t_elem *fim;
    int tamanho;
};

/* Cria uma lista vazia.
   Nao recebe parametros.
   Retorna a lista criada ou NULL se faltar memoria.
   A memoria da lista deve ser liberada depois
   usando lse_destruir. */
t_lse *lse_criar(void) {
    t_lse *lista = malloc(sizeof(t_lse));

    if (lista == NULL) {
        return NULL;
    }

    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;

    return lista;
}

/* Consulta a quantidade de elementos da lista.
   Recebe o ponteiro da lista.
   Retorna o tamanho ou 0 se a lista for NULL.
   Nao altera a lista nem libera memoria. */
int lse_tamanho(const t_lse *l) {
    if (l == NULL) return 0;
    return l->tamanho;
}

/* Consulta a primeira carga da lista.
   Recebe o ponteiro da lista.
   Retorna a primeira carga ou NULL se a lista
   estiver vazia ou for NULL.
   Nao remove elementos nem libera memoria. */
void *lse_primeiro(const t_lse *l) {
    if (l == NULL || l->inicio == NULL) return NULL;
    return l->inicio->carga;
}

/* Insere uma carga no inicio da lista.
   Recebe a lista e o ponteiro da carga.
   Retorna 1 se conseguir inserir e 0 se a lista
   for NULL ou se a alocacao falhar.
   Cria um novo no, mas nao copia nem libera a carga.
   Se a lista estava vazia, o novo no tambem vira o fim. */
int lse_inserir_inicio(t_lse *l, void *c) {
    if (l == NULL) {
        return 0;
    }

    t_elem *novo = criar_elem_lse(c);

    if (novo == NULL) {
        return 0;
    }

    novo->prox = l->inicio;
    if (l->inicio == NULL) {
        l->fim = novo;
    }
    l->inicio = novo;
    l->tamanho++;

    return 1;
}

/* Insere uma carga no final da lista.
   Recebe a lista e o ponteiro da carga.
   Retorna 1 se conseguir inserir e 0 se a lista
   for NULL ou se nao conseguir criar o novo no.
   Liga o novo no diretamente ao ultimo, usando o ponteiro fim,
   sem percorrer a lista.
   Aloca somente o no, sem copiar ou liberar a carga. */
int lse_inserir_fim(t_lse *l, void *c) {
    if (l == NULL) {
        return 0;
    }

    t_elem *novo = criar_elem_lse(c);
    if (novo == NULL) {
        return 0;
    }

    if (l->inicio == NULL) {
        l->inicio = novo;
    } else {
        l->fim->prox = novo;
    }
    l->fim = novo;

    l->tamanho++;
    return 1;
}

/* Remove o primeiro elemento da lista.
   Recebe o ponteiro da lista.
   Retorna a carga removida ou NULL se a lista
   estiver vazia ou for NULL.
   Atualiza o inicio e diminui o tamanho.
   Se a lista ficar vazia, o fim tambem passa a ser NULL.
   Libera somente o no, sem liberar a carga. */
void *lse_remover_inicio(t_lse *l) {
    if (l == NULL || l->tamanho == 0) {
        return NULL;
    }

    t_elem *prim = l->inicio;
    void *carga = prim->carga;
    l->inicio = prim->prox;
    if (l->inicio == NULL) {
        l->fim = NULL;
    }
    free(prim);
    l->tamanho--;

    return carga;
}

/* Procura uma carga na lista usando um comparador.
   Recebe a lista, a chave e a funcao comparadora.
   Retorna a primeira carga encontrada ou NULL
   se nao encontrar, ou se a lista ou o comparador
   forem NULL.
   Nao altera a lista nem libera memoria. */
void *lse_buscar(const t_lse *l, const void *ch, t_comparador cmp) {
    if (l == NULL || cmp == NULL) {
        return NULL;
    }

    t_elem *cam = l->inicio;
    while (cam != NULL) {
        if (cmp(cam->carga, ch) == 0) {
            return cam->carga;
        } else {
            cam = cam->prox;
        }
    }

    return NULL;
}

/* Procura e remove a primeira carga que corresponde a chave.
   Recebe a lista, a chave e a funcao comparadora.
   Retorna a carga removida ou NULL se nao encontrar,
   ou se a lista ou o comparador forem NULL.
   Ajusta os ponteiros e diminui o tamanho.
   Se remover o ultimo no, o fim passa a ser o no anterior.
   Libera somente o no removido.
   A carga continua sendo responsabilidade de quem a criou   */
void *lse_remover(t_lse *l, const void *ch, t_comparador cmp) {
    if (l == NULL || cmp == NULL) {
        return NULL;
    }

    bool achou = false;
    t_elem *cam = l->inicio;
    t_elem *ant = NULL;

    while (cam != NULL && !achou) {
        if (cmp(cam->carga, ch) == 0) {
            achou = true;
        } else {
            ant = cam;
            cam = cam->prox;
        }
    }

    if (!achou) {
        return NULL;
    }

    if (l->inicio == cam) {
        l->inicio = cam->prox;
    } else {
        ant->prox = cam->prox;
    }
    if (l->fim == cam) {
        l->fim = ant;
    }

    void *carga = cam->carga;
    free(cam);
    l->tamanho--;

    return carga;

}

int lse_inserir_ordenado(t_lse *l, void *c, t_comparador cmp) {
    if (l == NULL || cmp == NULL) {
        return 0;
    }

    t_elem *novo = criar_elem_lse(c);
    if (novo == NULL) {
        return 0;
    }

    t_elem *ant = NULL;
    t_elem *cam = l->inicio;

    while (cam != NULL && cmp(cam->carga, c) <= 0) {
        ant = cam;
        cam = cam->prox;
    }

    novo->prox = cam;
    if (ant == NULL) {
        l->inicio = novo;
    } else {
        ant->prox = novo;
    }
    if (cam == NULL) {
        l->fim = novo;
    }

    l->tamanho++;
    return 1;
}

/* Percorre todos os elementos da lista.
   Recebe a lista e uma funcao para visitar cada carga.
   Se a lista ou o callback forem NULL, nao faz nada.
   Nao retorna valor e nao libera memoria.
   Mantem a ordem e o tamanho da lista. */
void lse_percorrer(const t_lse *l, t_lse_visitar visitar) {
    if (l == NULL || visitar == NULL) {
        return;
    }

    t_elem *cam = l->inicio;
    while (cam != NULL) {
        visitar(cam->carga);
        cam = cam->prox;
    }
}

/* Destroi a lista e libera todos os seus nos.
   Recebe a lista e um callback opcional para liberar cargas.
   Se a lista for NULL, nao faz nada.
   Se o callback for NULL, libera somente os nos e a lista.
   Caso contrario, chama o callback para cada carga.
   Nao retorna nenhum valor. */
void lse_destruir(t_lse *l, t_lse_destruir_carga destruir_carga) {
    if (l == NULL) return;

    t_elem *cam = l->inicio;
    while (cam != NULL) {
        t_elem *prox = cam->prox;
        if (destruir_carga != NULL) {
            destruir_carga(cam->carga);
        }
        free(cam);
        cam = prox;
    }

    free(l);
}
