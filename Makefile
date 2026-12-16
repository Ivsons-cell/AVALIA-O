CC = gcc
CFLAGS = -Wall -Wextra -std=c99
OBJS = main.o entrada.o equipamento.o chamado.o relatorio.o

central_ti: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJS) central_ti
