/* M02: teste adicional, sem modificar arquivos existentes. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();
    assert(l != NULL && "lse_criar deve retornar uma lista valida");
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);
    lse_destruir(l, NULL);
}

static void teste_listas_independentes(void) {
    t_lse *a = lse_criar();
    t_lse *b = lse_criar();
    assert(a != NULL && b != NULL);
    assert(a != b);
    lse_destruir(a, NULL);
    assert(lse_tamanho(b) == 0); 
    assert(lse_primeiro(b) == NULL);
    lse_destruir(b, NULL);
}

static void teste_tamanho_nao_altera(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    for (int i = 0; i < 5; i++) {
        assert(lse_tamanho(l) == 0);
    }
    assert(lse_primeiro(l) == NULL);
    lse_destruir(l, NULL);
}

static void teste_primeiro_nao_altera(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    for (int i = 0; i < 5; i++) {
        assert(lse_primeiro(l) == NULL);
    }
    assert(lse_tamanho(l) == 0);
    lse_destruir(l, NULL);
}

static void teste_lista_nula(void) {
    assert(lse_tamanho(NULL) == 0);
    assert(lse_primeiro(NULL) == NULL);
    lse_destruir(NULL, NULL);
}

static void teste_criar_destruir_repetido(void) {
    for (int i = 0; i < 1000; i++) {
        t_lse *l = lse_criar();
        assert(l != NULL);
        lse_destruir(l, NULL);
    }
}

int main(void) {
    teste_lista_vazia(); 
    puts("  ok  teste_lista_vazia");
    teste_listas_independentes();
    puts("  ok  teste_listas_independentes");
    teste_tamanho_nao_altera();
    puts("  ok  teste_tamanho_nao_altera");
    teste_primeiro_nao_altera();
    puts("  ok  teste_primeiro_nao_altera");
    teste_lista_nula();
    puts("  ok  teste_lista_nula");
    teste_criar_destruir_repetido();
    puts("  ok  teste_criar_destruir_repetido");
    puts("M02: teste de contrato passou.");
    return 0;
}