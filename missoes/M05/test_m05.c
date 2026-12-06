/* Testes incrementais M05 — não acessar campos privados de t_lse/t_elem. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

typedef struct { int id; const char *titulo; } musica_t;
static int comparar_musica(const void *a, const void *b) {
    int x = ((const musica_t *)a)->id, y = ((const musica_t *)b)->id;
    return (x > y) - (x < y);
}
/*verifica a ordem(teste_vazia_inicio_meio_fim)*/
static int inteiros_esperados[4];
static int indice_inteiro = 0;

static void verificar_ordem_inteiros(void *carga) {
    assert(indice_inteiro < 4);
    assert(*(int *)carga == inteiros_esperados[indice_inteiro]);
    indice_inteiro++;
}
/*verificar a ordem dos elementos(teste_duplicados_estaveis)*/
static const musica_t *musicas_esperadas[4];
static int indice_musica = 0;

static void verificar_ordem_musicas(void *carga) {
    assert(indice_musica < 4);
    assert(carga == musicas_esperadas[indice_musica]);
    indice_musica++;
}


static void teste_vazia_inicio_meio_fim(void) {
    t_lse *l = lse_criar(); assert(l);
    int a = 30, b = 10, c = 20, d = 40;
    /* lista inicialmente vazia */
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);
    /* inserção na lista vazia */
    assert(lse_inserir_ordenado(l, &a, comparar_int) == 1);
    assert(lse_tamanho(l) == 1);
    assert(*(int *)lse_primeiro(l) == 30);
    /* inserção no início */
    assert(lse_inserir_ordenado(l, &b, comparar_int) == 1);
    assert(lse_tamanho(l) == 2);
    assert(*(int *)lse_primeiro(l) == 10);
    /* inserção no meio */
    assert(lse_inserir_ordenado(l, &c, comparar_int) == 1);
    assert(lse_tamanho(l) == 3);
    assert(*(int *)lse_primeiro(l) == 10);
    /* inserção no fim */
    assert(lse_inserir_ordenado(l, &d, comparar_int) == 1);
    assert(lse_tamanho(l) == 4);
    /* verificação da ordem dos elementos */
    inteiros_esperados[0] = b;
    inteiros_esperados[1] = c;
    inteiros_esperados[2] = a;
    inteiros_esperados[3] = d;

    indice_inteiro = 0;
    lse_percorrer(l, verificar_ordem_inteiros);
    assert(indice_inteiro == 4);

    lse_destruir(l, NULL);
}

static void teste_duplicados_estaveis(void) {
    musica_t a={10,"primeira"}, b={10,"segunda"}, c={5,"menor"}, d={10,"terceira"};
    t_lse *l=lse_criar(); assert(l);
 
    /* inserindo elementos com a mesma chave */
    assert(lse_inserir_ordenado(l, &a, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &b, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &d, comparar_musica) == 1);
    
    assert(lse_tamanho(l) == 3);
    musicas_esperadas[0] = &a;
    musicas_esperadas[1] = &b;
    musicas_esperadas[2] = &d;
    assert(lse_inserir_ordenado(l, &c, comparar_musica) == 1);
    assert(lse_tamanho(l) == 4);
    musicas_esperadas[0] = &c;
    musicas_esperadas[1] = &a;
    musicas_esperadas[2] = &b;
    musicas_esperadas[3] = &d;

    indice_musica = 0;
    lse_percorrer(l, verificar_ordem_musicas);
    assert(indice_musica == 4);

    lse_destruir(l, NULL);
    
}

static void teste_invalido_e_reinsercao(void) {
    t_lse *l = lse_criar(); assert(l);
    int a = 10, b = 20;
    assert(lse_inserir_ordenado(l, &a, comparar_int) == 1);
    assert(lse_inserir_ordenado(NULL, &b, comparar_int) == 0);
    assert(lse_inserir_ordenado(l, &b, NULL) == 0);
    assert(lse_tamanho(l) == 1);
    assert(lse_primeiro(l) == &a);
    assert(lse_inserir_ordenado(l, &b, comparar_int) == 1);
    assert(lse_tamanho(l) == 2);
    assert(lse_primeiro(l) == &a);

    lse_destruir(l, NULL);
}
int main(void) {
    teste_vazia_inicio_meio_fim();
    teste_duplicados_estaveis();
    teste_invalido_e_reinsercao();
    puts("M05: todos os testes passaram.");
    return 0;
}
