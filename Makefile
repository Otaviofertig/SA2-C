CC     = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99
SRCS   = src/main.c src/buscas.c src/arvore.c
TARGET = experimento

.PHONY: all run clean graficos

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

run: all
	./$(TARGET)

graficos:
	python graficos/gerar_graficos.py

clean:
	rm -f $(TARGET) $(TARGET).exe src/*.o
