CC = gcc
CFLAGS = -Wall -Wextra -std=c99

router: main.o packet.o stack.o queue.o router.o
	$(CC) $(CFLAGS) -o router main.o packet.o stack.o queue.o router.o

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o router
