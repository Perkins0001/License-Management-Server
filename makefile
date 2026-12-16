all: servidor.c cliente.c logger.c
	gcc logger.c -o logger
	gcc servidor.c -o servidor
	gcc cliente.c -o cliente
clean:
	rm logger
	rm cliente
	rm servidor
