CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -O2
EXEC    = t3

all: $(EXEC) gerador

$(EXEC): main.o ranking.o usuarios.o coluna.o
	$(CC) $(CFLAGS) -o $@ $^

gerador: gerador.c
	$(CC) $(CFLAGS) -o $@ $<

main.o: main.c faixa.h ranking.h usuarios.h coluna.h
ranking.o: ranking.c ranking.h faixa.h
usuarios.o: usuarios.c usuarios.h
coluna.o: coluna.c coluna.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(EXEC)
	./$(EXEC)

clean:
	rm -f *.o $(EXEC) gerador

.PHONY: all run clean