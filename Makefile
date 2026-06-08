CC     = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99
SRCS   = src/main.c src/buscas.c src/arvore.c
TARGET = experimento

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe src/*.o
