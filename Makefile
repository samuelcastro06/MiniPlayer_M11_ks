
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude
BUILD = build
APP = $(BUILD)/miniplayer$(EXEEXT)

# Comandos para Windows e Linux
ifeq ($(OS),Windows_NT)
EXEEXT = .exe
MKDIR_BUILD = if not exist "$(BUILD)" mkdir "$(BUILD)"
RUN_TEST_MUSICA = .\$(BUILD)\test_musica.exe
REMOVE_BUILD = if exist "$(BUILD)" rmdir /S /Q "$(BUILD)"
else
MKDIR_BUILD = mkdir -p "$(BUILD)"
RUN_TEST_MUSICA = ./$(BUILD)/test_musica
REMOVE_BUILD = rm -rf "$(BUILD)"
endif

.PHONY: all test clean test_missoes

all: $(APP)

$(BUILD):
	$(MKDIR_BUILD)

$(APP): src/main.c src/miniplayer.c src/pilha.c src/fila.c src/lse.c src/musica.c src/player.c src/persistencia.c include/miniplayer.h include/pilha.h include/fila.h include/lse.h include/musica.h include/player.h include/persistencia.h | $(BUILD)
	$(CC) $(CFLAGS) src/main.c src/miniplayer.c src/pilha.c src/fila.c src/lse.c src/musica.c src/player.c src/persistencia.c -o $@

$(BUILD)/test_musica$(EXEEXT): tests/test_musica.c src/musica.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@

test: $(BUILD)/test_musica$(EXEEXT)
	$(RUN_TEST_MUSICA)

clean:
	$(REMOVE_BUILD)

# Testes incrementais das missoes

ARQUIVOS_MISSOES := $(wildcard missoes/M*/Makefile.incremental)

TESTES_MISSOES := $(patsubst missoes/M%/Makefile.incremental,test_m%,$(ARQUIVOS_MISSOES))

-include $(ARQUIVOS_MISSOES)

test_missoes: $(TESTES_MISSOES)
