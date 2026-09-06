CC = clang
CFLAGS = -Wall -Wextra -std=c99 -O2
LDLIBS = -lm -leditline
PREFIX ?= /usr/local
DESTDIR ?=

all: sbc

sbc: main.o sbcobj.o sbcstack.o sbccompiler.o sbcfunctions.o sbcalloc.o
	$(CC) $(CFLAGS) -o sbc main.o sbcobj.o sbcstack.o sbccompiler.o sbcfunctions.o sbcalloc.o $(LDLIBS)

main.o: main.c sbcstack.h sbcobj.h sbcalloc.h
	$(CC) $(CFLAGS) -c main.c -o main.o

sbcobj.o: sbcobj.c sbcobj.h sbcfunctions.h
	$(CC) $(CFLAGS) -c sbcobj.c -o sbcobj.o

sbcstack.o: sbcstack.c sbcstack.h sbcobj.h
	$(CC) $(CFLAGS) -c sbcstack.c -o sbcstack.o

sbccompiler.o: sbccompiler.c sbccompiler.h sbcstack.h sbcobj.h sbcalloc.h
	$(CC) $(CFLAGS) -c sbccompiler.c -o sbccompiler.o

sbcfunctions.o: sbcfunctions.c sbcfunctions.h sbcobj.h sbcalloc.h
	$(CC) $(CFLAGS) -c sbcfunctions.c -o sbcfunctions.o

sbcalloc.o: sbcalloc.c
	$(CC) $(CFLAGS) -c sbcalloc.c -o sbcalloc.o

install:
	install -Dm755 sbc $(DESTDIR)$(PREFIX)/bin/sbc

clean:
	rm sbc main.o sbcobj.o sbcstack.o sbccompiler.o sbcfunctions.o sbcalloc.o

.PHONY: all install clean
