# Comandos básicos do app Pebble.
# O binário instalado pelo uv fica em ~/.local/bin quando não está no PATH.

PEBBLE ?= $(or $(shell command -v pebble 2>/dev/null),$(HOME)/.local/bin/pebble)
PLATFORM ?=
# basalt=Time, chalk=Time Round, emery=Time 2, flint=2 Duo, gabbro=Round 2.
EMU_PLATFORM ?= basalt
PBW ?= build/pebbleCurrencyExchangeApp.pbw

.PHONY: help build clean rebuild install emulator logs screenshot kill wipe size

help:
	@echo "make build              compila o .pbw"
	@echo "make clean              apaga a pasta build"
	@echo "make rebuild            clean e build"
	@echo "make emulator           compila e abre no emulador (padrão: basalt)"
	@echo "make emulator PLATFORM=aplite|basalt|chalk|emery|flint|gabbro"
	@echo "make install            instala no relógio conectado"
	@echo "make logs               mostra os logs do app"
	@echo "make screenshot         captura a tela do relógio ou do emulador"
	@echo "make kill               encerra o emulador"
	@echo "make wipe               apaga os dados do emulador"
	@echo "make size               mostra o tamanho (PLATFORM=..., padrão basalt)"

build:
	$(PEBBLE) build

clean:
	$(PEBBLE) clean

rebuild: clean build

install: build
	$(PEBBLE) install $(PBW)

emulator: build
	$(PEBBLE) install --emulator $(or $(PLATFORM),$(EMU_PLATFORM)) $(PBW)

logs:
	$(PEBBLE) logs

screenshot:
	$(PEBBLE) screenshot

kill:
	$(PEBBLE) kill

wipe:
	$(PEBBLE) wipe

size:
	$(PEBBLE) analyze-size --summary build/$(or $(PLATFORM),$(EMU_PLATFORM))/pebble-app.elf
