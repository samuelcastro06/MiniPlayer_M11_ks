/* Testes aditivos da M03. Executar a partir da raiz com o Makefile incremental. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "lse.h"

static int posicao = 0;
static int visitas = 0;

static void contar_visitas(void *carga) {
    (void)carga;
    visitas++;
}

static void verificar_ordem(void *carga) {
    int esperado[] = {30, 20, 10};

    assert(carga != NULL);
    assert(posicao < 3);
    assert(*(int *)carga == esperado[posicao]);

    posicao++;
}

static int cargas_liberadas = 0;

static void destruir_int(void *carga) {
    assert(carga != NULL);

    free(carga);
    cargas_liberadas++;
}
static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();

    assert(l != NULL);
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);
    visitas = 0;
    lse_percorrer(l, contar_visitas);
    assert(visitas == 0);
    visitas = 0;
    lse_percorrer(NULL, contar_visitas);
    assert(visitas == 0);
    lse_percorrer(l, NULL);

    lse_destruir(l, NULL);
}
static void teste_encadeamento_e_percurso(void) {
    t_lse *l = lse_criar();

    int a = 10;
    int b = 20;
    int c = 30;

    assert(l != NULL);

    assert(lse_inserir_inicio(l, &a) == 1);
    assert(lse_tamanho(l) == 1);
    assert(lse_primeiro(l) == &a);

    visitas = 0;
    lse_percorrer(l, contar_visitas);
    assert(visitas == 1);
    assert(lse_inserir_inicio(l, &b) == 1);
    assert(lse_inserir_inicio(l, &c) == 1);

    assert(lse_tamanho(l) == 3);
    assert(lse_primeiro(l) == &c);

    posicao = 0;
    lse_percorrer(l, verificar_ordem);

    assert(posicao == 3);

    lse_destruir(l, NULL);
}
static void teste_carga_generica(void) {
    t_lse *l = lse_criar();

    int numero = 25;
    char letra = 'A';

    assert(l != NULL);

    assert(lse_inserir_inicio(l, &numero) == 1);
    assert(lse_inserir_inicio(l, &letra) == 1);

    assert(lse_tamanho(l) == 2);
    assert(lse_primeiro(l) == &letra);
    assert(*(char *)lse_primeiro(l) == 'A');

    lse_destruir(l, NULL);
}
static void teste_destruicao_com_callback(void) {
    t_lse *l = lse_criar();

    assert(l != NULL);

    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));

    assert(a != NULL);
    assert(b != NULL);

    *a = 10;
    *b = 20;

    assert(lse_inserir_inicio(l, a) == 1);
    assert(lse_inserir_inicio(l, b) == 1);

    assert(lse_tamanho(l) == 2);

    cargas_liberadas = 0;

    lse_destruir(l, destruir_int);

    assert(cargas_liberadas == 2);
}
int main(void) {
    teste_lista_vazia();
    teste_encadeamento_e_percurso();
    teste_carga_generica();
    teste_destruicao_com_callback();
    assert(lse_inserir_inicio(NULL, NULL) == 0);
    puts("M03: todos os testes passaram.");
    return 0;
}
