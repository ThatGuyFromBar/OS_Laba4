CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -fPIC
LDFLAGS = -ldl

all: libs prog1 prog2

libs:
	$(CC) $(CFLAGS) -c lib/impl1.c -o lib/impl1.o
	$(CC) $(CFLAGS) -c lib/impl2.c -o lib/impl2.o
	$(CC) -shared lib/impl1.o -o lib/libimpl1.so
	$(CC) -shared lib/impl2.o -o lib/libimpl2.so

prog1: libs
	$(CC) $(CFLAGS) prog1/main.c -L./lib -limpl1 -Wl,-rpath,'$$ORIGIN/../lib' -o prog1/prog1

prog2: libs
	$(CC) $(CFLAGS) prog2/main.c $(LDFLAGS) -o prog2/prog2

clean:
	rm -f lib/*.o lib/*.so prog1/prog1 prog2/prog2

.PHONY: all libs prog1 prog2 clean