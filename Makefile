CC = gcc
CFLAGS = -Wall -Wextra -std=c99

router: main.o packet.o stack.o queue.o router.o screen.o
	$(CC) $(CFLAGS) -o router main.o packet.o stack.o queue.o router.o screen.o

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o router
