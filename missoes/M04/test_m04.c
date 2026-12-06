/* M04: testes incrementais. Não modificar asserções para ocultar defeitos. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

static int comparar_int(const void *carga, const void *chave) {
    int a = *(const int *)carga, b = *(const int *)chave;
    return (a > b) - (a < b);
}
typedef struct { int id; char titulo[32]; } musica_t;
static int comparar_musica_id(const void *carga, const void *chave) {
    int a = ((const musica_t *)carga)->id;
    int b = *(const int *)chave;
    return (a > b) - (a < b);
}
static const void *esperados[8];
static int visitas;
static void verificar(void *carga) {
    assert(visitas < 8);
    assert(carga == esperados[visitas]);
    visitas++;
}
static void conferir(t_lse *l, int n) {
    assert(lse_tamanho(l) == n);
    visitas = 0;
    lse_percorrer(l, verificar);
    assert(visitas == n);
}

static void teste_inserir_fim_e_buscar(void) {
    int a=10,b=20,c=30,ausente=99;
    t_lse *l=lse_criar();
    assert(l);

    assert(lse_tamanho(l)==0);
    assert(lse_buscar(l,&a,comparar_int)==NULL);

    assert(lse_inserir_fim(l,&a)==1);
    assert(lse_inserir_fim(l,&b)==1);
    assert(lse_inserir_fim(l,&c)==1);

    esperados[0]=&a;
    esperados[1]=&b;
    esperados[2]=&c;
    conferir(l,3);

    assert(lse_primeiro(l)==&a);

    assert(lse_buscar(l,&a,comparar_int)==&a);
    assert(lse_buscar(l,&b,comparar_int)==&b);
    assert(lse_buscar(l,&c,comparar_int)==&c);
    assert(lse_buscar(l,&ausente,comparar_int)==NULL);

    conferir(l,3);

    lse_destruir(l,NULL);
}

static void teste_remover_cabeca_meio_cauda(void) {
    int a=10,b=20,c=30,d=40;
    t_lse *l=lse_criar();
    assert(l);

    assert(lse_inserir_fim(l,&a)==1);
    assert(lse_inserir_fim(l,&b)==1);
    assert(lse_inserir_fim(l,&c)==1);
    assert(lse_inserir_fim(l,&d)==1);

    esperados[0]=&a;
    esperados[1]=&b;
    esperados[2]=&c;
    esperados[3]=&d;
    conferir(l,4);

    assert(lse_remover(l,&b,comparar_int)==&b);
    esperados[0]=&a;
    esperados[1]=&c;
    esperados[2]=&d;
    conferir(l,3);

    assert(lse_remover(l,&d,comparar_int)==&d);
    esperados[0]=&a;
    esperados[1]=&c;
    conferir(l,2);

    assert(lse_remover(l,&a,comparar_int)==&a);
    esperados[0]=&c;
    conferir(l,1);

    
    assert(lse_remover(l,&c,comparar_int)==&c);
    conferir(l,0);

    int e=5,f=5,g=8;

    assert(lse_inserir_fim(l,&e)==1);
    assert(lse_inserir_fim(l,&f)==1);
    assert(lse_inserir_fim(l,&g)==1);

    assert(lse_remover(l,&e,comparar_int)==&e);

    esperados[0]=&f;
    esperados[1]=&g;
    conferir(l,2);

    assert(lse_buscar(l,&e,comparar_int)==&f);

    lse_destruir(l,NULL);

}


static void teste_remover_inicio(void) {
    int a=5,b=5,c=8,ausente=99;
    t_lse *l=lse_criar();
    assert(l);

    assert(lse_remover_inicio(l)==NULL);

    assert(lse_inserir_fim(l,&a)==1);
    assert(lse_inserir_fim(l,&b)==1);
    assert(lse_inserir_fim(l,&c)==1);

    esperados[0]=&a;
    esperados[1]=&b;
    esperados[2]=&c;
    conferir(l,3);

    assert(lse_remover_inicio(l)==&a);
    esperados[0]=&b;
    esperados[1]=&c;
    conferir(l,2);

    assert(lse_remover_inicio(l)==&b);
    esperados[0]=&c;
    conferir(l,1);

    assert(lse_remover_inicio(l)==&c);
    conferir(l,0);

    
    assert(lse_remover_inicio(l)==NULL);
    assert(lse_buscar(l,&ausente,comparar_int)==NULL);

    assert(lse_inserir_fim(l,&a)==1);
    esperados[0]=&a;
    conferir(l,1);

    assert(lse_remover_inicio(l)==&a);
    conferir(l,0);

    lse_destruir(l,NULL);

}

static void teste_generico_musicas(void) {
    musica_t a={11,"A"}, b={22,"B"};
    int chave=22;
    t_lse *l=lse_criar(); assert(l);
    assert(lse_inserir_fim(l,&a)==1);
    assert(lse_inserir_fim(l,&b)==1);
    assert(lse_buscar(l,&chave,comparar_musica_id)==&b);
    assert(lse_remover(l,&chave,comparar_musica_id)==&b);
    esperados[0]=&a; conferir(l,1);
    lse_destruir(l,NULL);
}


static void teste_argumentos_invalidos(void) {
    int x=1, y=2;
    t_lse *l=lse_criar();
    assert(l);

    assert(lse_inserir_fim(NULL,&x)==0);
    assert(lse_buscar(NULL,&x,comparar_int)==NULL);
    assert(lse_remover(NULL,&x,comparar_int)==NULL);
    assert(lse_remover_inicio(NULL)==NULL);

    assert(lse_buscar(l,&x,comparar_int)==NULL);
    assert(lse_remover(l,&x,comparar_int)==NULL);

    assert(lse_inserir_inicio(l,&x)==1);

    assert(lse_buscar(l,&x,NULL)==NULL);
    assert(lse_remover(l,&x,NULL)==NULL);
    assert(lse_remover(l,&y,comparar_int)==NULL);

    esperados[0]=&x;
    conferir(l,1);

    lse_destruir(l,NULL);
}

int main(void) {
    teste_inserir_fim_e_buscar();
    teste_remover_cabeca_meio_cauda();
    teste_remover_inicio();
    teste_generico_musicas();
    teste_argumentos_invalidos();
    puts("M04: todos os testes passaram.");
    return 0;
}
