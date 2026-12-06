
#include "musica.h"
#include <stddef.h>
#include "string.h"
#include "stdlib.h"
#include "assert.h"

/* Cria uma nova musica na memoria.
   Recebe o id, titulo, artista e duracao da musica.
   Retorna o ponteiro da musica criada ou NULL
   se nao conseguir reservar memoria.
   O titulo e o artista sao copiados com limite de
   79 caracteres, deixando espaco para o '\0'.
   Quem recebe a musica deve liberar a memoria depois
   usando musica_destruir.
   Titulo e artista devem ser ponteiros validos. */
t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao) {

    t_musica *nova = malloc(sizeof(t_musica));
    if(nova == NULL){
        return NULL;
    }
    nova->id = id;
    strncpy(nova->titulo, titulo, 79);
    nova->titulo[79] = '\0';
    strncpy(nova->artista, artista, 79);
    nova->artista[79] = '\0';
    nova->duracao = duracao;

    return nova;
}

/* Libera a memoria de uma musica criada anteriormente.
   Recebe o ponteiro da musica como void *.
   Nao retorna nenhum valor.
   O ponteiro precisa ser valido e diferente de NULL.
   Usa assert para verificar se a carga nao e NULL.
   Depois de liberar, a memoria nao pode mais ser usada. */
void musica_destruir(void *carga) {
    assert(carga != NULL);

    free((t_musica*)carga);
}
