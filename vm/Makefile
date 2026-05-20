CC=gcc
CFLAGS=-g -Wall -Wextra -Wswitch-enum -std=c17 -pedantic
LIBS=

vm: main.c
		$(CC) $(CFLAGS) -o vm main.c $(LIBS)

run:  vm
		@./vm
clean:
	del vm.exe;