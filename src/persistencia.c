#include "persistencia.h"
#include "musica.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

/* Contexto privado usado pelos callbacks do percurso. */
static FILE *arquivo;
static int erro;

static int texto_valido(const char *texto) {
    int i = 0;
    while (i < 80 && texto[i] != '\0') {
        if (texto[i] == ';' || texto[i] == '\r' || texto[i] == '\n')
            return 0;
        i++;
    }
    return i > 0 && i < 80;
}

static void validar(void *carga) {
    t_musica *m = carga;
    if (m == NULL || !texto_valido(m->titulo) ||
        !texto_valido(m->artista) || m->duracao < 0) erro = 1;
}

static void escrever(void *carga) {
    t_musica *m = carga;
    if (!erro && fprintf(arquivo, "%d;%s;%s;%d\n", m->id, m->titulo,
                         m->artista, m->duracao) < 0) erro = 1;
}

/* Valida antes de abrir o arquivo para nao apagar dados em caso de registro invalido. */
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    arquivo = NULL;
    erro = 0;
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0')
        return 0;
    lse_percorrer(biblioteca, validar);
    if (erro)
        return 0;
    arquivo = fopen(caminho, "w");
    if (arquivo == NULL)
        return 0;
    lse_percorrer(biblioteca, escrever);
    if (fclose(arquivo) != 0)
        erro = 1;
    arquivo = NULL;
    return !erro;
}

static int numero_valido(const char *texto, int *numero) {
    const char *cam = texto;
    char *fim;
    if (*cam == '+' || *cam == '-')
        cam++;
    if (*cam == '\0')
        return 0;
    while (*cam != '\0') {
        if (*cam < '0' || *cam > '9')
            return 0;
        cam++;
    }
    errno = 0;
    long valor = strtol(texto, &fim, 10);
    if (errno == ERANGE || *fim != '\0' || valor < INT_MIN || valor > INT_MAX)
        return 0;
    *numero = (int)valor;
    return 1;
}

/* Separa os campos sem perder campos vazios. */
static int inserir_registro(t_lse *lista, char *linha) {
    char *cam = linha;
    char *campos[4];
    int id, duracao;
    campos[0] = linha;
    for (int i = 1; i < 4; i++) {
        cam = strchr(cam, ';');
        if (cam == NULL)
            return 0;
        *cam = '\0';
        cam++;
        campos[i] = cam;
    }
    if (!numero_valido(campos[0], &id) || !texto_valido(campos[1]) ||
        !texto_valido(campos[2]) || !numero_valido(campos[3], &duracao) || duracao < 0) return 0;
    t_musica *m = musica_criar(id, campos[1], campos[2], duracao);
    if (m == NULL)
        return 0;
    if (!lse_inserir_fim(lista, m)) {
        musica_destruir(m);
        return 0;
    }
    return 1;
}

/* Le os bytes com limite e retorna uma nova lista dona das musicas.
   Em erro, fecha o arquivo e libera toda a lista parcial. */
t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0')
        return NULL;
    /* Modo binario de leitura evita conversoes do Windows (CRLF e Ctrl-Z). */
    FILE *f = fopen(caminho, "rb");
    if (f == NULL)
        return NULL;
    t_lse *lista = lse_criar();
    if (lista == NULL) {
        fclose(f);
        return NULL;
    }
    char linha[256];
    int c, i = 0, falha = 0;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') {
            if (i > 0 && linha[i-1] == '\r')
                i--;
            linha[i] = '\0';
            if (!inserir_registro(lista, linha)) {
                falha = 1;
                break;
            }
            i = 0;
        } else {
            if (c == 0 || i == 255) {
                falha = 1;
                break;
            }
            linha[i++] = (char)c;
        }
    }
    if (ferror(f))
        falha = 1;
    if (!falha && i > 0) {
        linha[i] = '\0';
        if (!inserir_registro(lista, linha))
            falha = 1;
    }
    if (fclose(f) != 0)
        falha = 1;
    if (falha) {
        lse_destruir(lista, musica_destruir);
        return NULL;
    }
    return lista;
}
