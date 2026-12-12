#include "miniplayer.h"
#include "musica.h"
#include "lse.h"
#include "player.h"
#include "persistencia.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

/* Descarta o restante da linha se a entrada for muito longa. */
static int ler_linha(char *texto, int tamanho) {
    int c;
    int i = 0;
    int invalido = 0;

    while ((c = getchar()) != '\n' && c != EOF) {
        if (c == 0 || i >= tamanho - 1) {
            invalido = 1;
        } else {
            texto[i] = (char)c;
            i++;
        }
    }
    texto[i] = '\0';
    if (c == EOF && (i == 0 || ferror(stdin))) {
        return 0;
    }
    return !invalido;
}

static int ler_numero(int *numero) {
    char texto[80];
    char *fim;
    long valor;

    if (!ler_linha(texto, sizeof texto)) {
        return 0;
    }
    errno = 0;
    valor = strtol(texto, &fim, 10);
    if (fim == texto || *fim != '\0' || errno == ERANGE ||
        valor < INT_MIN || valor > INT_MAX) {
        return 0;
    }
    *numero = (int)valor;
    return 1;
}

static int ler_texto(char *texto) {
    return ler_linha(texto, 80) && texto[0] != '\0' &&
           strpbrk(texto, ";\r\n") == NULL;
}

static void mostrar_musica(void *carga) {
    t_musica *m = carga;
    if (m == NULL) {
        puts("Nenhuma musica.");
        return;
    }
    printf("%d; %s; %s; %d s\n", m->id, m->titulo, m->artista, m->duracao);
}

static void cadastrar(t_lse *biblioteca) {
    int id;
    int duracao;
    char titulo[80];
    char artista[80];

    printf("ID: ");
    if (!ler_numero(&id)) {
        puts("ID invalido.");
        return;
    }
    printf("Titulo: ");
    if (!ler_texto(titulo)) {
        puts("Titulo invalido.");
        return;
    }
    printf("Artista: ");
    if (!ler_texto(artista)) {
        puts("Artista invalido.");
        return;
    }
    printf("Duracao em segundos: ");
    if (!ler_numero(&duracao) || duracao < 0) {
        puts("Duracao invalida.");
        return;
    }
    t_musica *m = musica_criar(id, titulo, artista, duracao);
    if (m == NULL) {
        puts("Falha ao criar musica.");
        return;
    }
    if (!lse_inserir_fim(biblioteca, m)) {
        musica_destruir(m);
        puts("Falha ao cadastrar musica.");
        return;
    }
    puts("Musica cadastrada.");
}

/* A ocorrencia distingue IDs repetidos pela ordem da biblioteca. */
static int ocorrencia;

static int comparar_id(const void *carga, const void *chave) {
    const t_musica *m = carga;
    const int *id = chave;
    if (m->id == *id) {
        ocorrencia--;
        if (ocorrencia == 0) {
            return 0;
        }
    }
    return 1;
}

static t_musica *localizar(t_lse *biblioteca) {
    int id;
    printf("ID: ");
    if (!ler_numero(&id)) {
        puts("ID invalido.");
        return NULL;
    }
    printf("Ocorrencia do ID (1 para a primeira): ");
    if (!ler_numero(&ocorrencia) || ocorrencia <= 0) {
        puts("Ocorrencia invalida.");
        return NULL;
    }
    t_musica *m = lse_buscar(biblioteca, &id, comparar_id);
    if (m == NULL) {
        puts("Musica nao encontrada.");
    }
    return m;
}

static void carregar(t_lse **biblioteca, t_player **player) {
    t_lse *nova = biblioteca_carregar("data/biblioteca.txt");
    if (nova == NULL) {
        puts("Falha ao carregar. Sessao mantida.");
        return;
    }
    t_player *novo = player_criar();
    if (novo == NULL) {
        lse_destruir(nova, musica_destruir);
        puts("Falha ao criar player. Sessao mantida.");
        return;
    }
    /* So troca a sessao depois de criar os dois recursos. */
    player_destruir(*player);
    lse_destruir(*biblioteca, musica_destruir);
    *biblioteca = nova;
    *player = novo;
    puts("Biblioteca carregada. Player vazio.");
}

static void menu(void) {
    puts("\nMiniPlayer");
    puts("1 - Cadastrar musica");
    puts("2 - Listar musicas");
    puts("3 - Localizar musica");
    puts("4 - Reproduzir musica");
    puts("5 - Consultar atual");
    puts("6 - Enfileirar musica");
    puts("7 - Consultar proxima");
    puts("8 - Proximo");
    puts("9 - Anterior");
    puts("10 - Avancar");
    puts("11 - Salvar biblioteca");
    puts("12 - Carregar biblioteca");
    puts("0 - Sair");
    printf("Opcao: ");
}

void miniplayer_exibir_apresentacao(void) {
    t_lse *biblioteca = lse_criar();
    if (biblioteca == NULL) {
        puts("Falha ao criar biblioteca.");
        return;
    }
    t_player *player = player_criar();
    if (player == NULL) {
        lse_destruir(biblioteca, musica_destruir);
        puts("Falha ao criar player.");
        return;
    }

    int opcao;
    t_musica *m;
    while (1) {
        menu();
        if (!ler_numero(&opcao)) {
            if (feof(stdin) || ferror(stdin)) {
                break;
            }
            puts("Opcao invalida.");
            continue;
        }
        if (opcao == 0) {
            break;
        }
        switch (opcao) {
            case 1:
                cadastrar(biblioteca);
                break;
            case 2:
                if (lse_tamanho(biblioteca) == 0) {
                    puts("Biblioteca vazia.");
                }
                lse_percorrer(biblioteca, mostrar_musica);
                break;
            case 3:
                m = localizar(biblioteca);
                if (m != NULL) {
                    mostrar_musica(m);
                }
                break;
            case 4:
                m = localizar(biblioteca);
                if (m != NULL) {
                    if (player_reproduzir(player, m)) {
                        mostrar_musica(player_atual(player));
                    } else {
                        puts("Falha ao reproduzir.");
                    }
                }
                break;
            case 5:
                mostrar_musica(player_atual(player));
                break;
            case 6:
                m = localizar(biblioteca);
                if (m != NULL) {
                    if (player_enfileirar(player, m)) {
                        puts("Musica enfileirada.");
                    } else {
                        puts("Falha ao enfileirar.");
                    }
                }
                break;
            case 7:
                mostrar_musica(player_proxima(player));
                break;
            case 8:
                if (player_proximo(player)) {
                    mostrar_musica(player_atual(player));
                } else {
                    puts("Nao foi possivel ir para a proxima.");
                }
                break;
            case 9:
                if (player_anterior(player)) {
                    mostrar_musica(player_atual(player));
                } else {
                    puts("Nao foi possivel voltar.");
                }
                break;
            case 10:
                if (player_avancar(player)) {
                    mostrar_musica(player_atual(player));
                } else {
                    puts("Nao foi possivel avancar.");
                }
                break;
            case 11:
                if (biblioteca_salvar(biblioteca, "data/biblioteca.txt")) {
                    puts("Biblioteca salva.");
                } else {
                    puts("Falha ao salvar.");
                }
                break;
            case 12:
                carregar(&biblioteca, &player);
                break;
            default:
                puts("Opcao invalida.");
        }
    }
    /* O player usa as musicas da biblioteca. */
    player_destruir(player);
    lse_destruir(biblioteca, musica_destruir);
}
