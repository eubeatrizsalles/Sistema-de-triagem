CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
OBJS = main.o clinica.o fila.o lista.o paciente.o

clinica: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJS) clinica

.PHONY: clean
