all: send rec server client

base: server client

eventfd: send rec

send: eventfd/send.c
	gcc -o send eventfd/send.c

rec: eventfd/rec.c
	gcc -o rec eventfd/rec.c

clean:
	rm -f send rec server client tmp

server: server.c
	gcc -o server server.c

client: client.c
	gcc -o client client.c
