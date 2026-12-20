PREFIX  ?= /usr/local
DESTDIR ?=

all: sbc

sbc: Sbc.hs
	ghc -O2 -Wall -outputdir build -o sbc Sbc.hs

install: sbc
	install -Dm755 sbc $(DESTDIR)$(PREFIX)/bin/sbc

clean:
	rm -rf build sbc

.PHONY: all clean install
