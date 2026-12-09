CC        := gcc
CFLAGS    := -Wall -Wextra -std=c11 -g \
	-Isrc/nucleo \
	-Isrc/fase1 \
	-Isrc/fase2 \
	-Isrc/eventos \
	-Isrc/finais \
	-Isrc/ui

BUILD_DIR := build
TARGET    := $(BUILD_DIR)/ascensao_e_queda.exe

SRCS := \
	src/nucleo/main.c \
	src/nucleo/jogo.c \
	src/fase1/fase1.c \
	src/fase2/fase2.c \
	src/eventos/eventos.c \
	src/finais/finais.c \
	src/ui/ui.c

OBJS := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(SRCS))

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

$(BUILD_DIR)/%.o: src/%.c
	@if not exist "$(subst /,\,$(dir $@))" mkdir "$(subst /,\,$(dir $@))"
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	$(subst /,\,$(TARGET))

clean:
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"