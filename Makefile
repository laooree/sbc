CC = clang
CFLAGS = -Wall -Wextra -O2
LDLIBS = -lm
PREFIX ?= /usr/local
DESTDIR ?=

all: sbc

sbc: main.o sbcobj.o sbcstack.o sbccompiler.o
	$(CC) $(CFLAGS) -o sbc main.o sbcobj.o sbcstack.o sbccompiler.o $(LDLIBS)

main.o: main.c sbcstack.h sbcobj.h
	$(CC) $(CFLAGS) -c main.c -o main.o

sbcobj.o: sbcobj.c sbcobj.h
	$(CC) $(CFLAGS) -c sbcobj.c -o sbcobj.o

sbcstack.o: sbcstack.c sbcstack.h sbcobj.h
	$(CC) $(CFLAGS) -c sbcstack.c -o sbcstack.o

sbccompiler.o: sbccompiler.c sbccompiler.h sbcstack.h sbcobj.h
	$(CC) $(CFLAGS) -c sbccompiler.c -o sbccompiler.o

install:
	install -Dm755 sbc $(DESTDIR)$(PREFIX)/bin/sbc

clean:
	rm sbc main.o sbcstack.o sbccompiler.o sbcobj.o

.PHONY: all install clean
