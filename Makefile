# The C compiler. Almost every Unix has one called "cc" (often it is gcc).
# To choose another:  make CC=gcc
CC = cc

# "make install" puts the program in PREFIX/bin.
# To install for every user:  sudo make install PREFIX=/usr/local
PREFIX = $(HOME)/.local

cal: cal.c
	$(CC) -std=gnu11 -Wall -Wextra -o cal cal.c

install: cal
	mkdir -p $(PREFIX)/bin
	install -m 755 cal $(PREFIX)/bin/cal

uninstall:
	rm -f $(PREFIX)/bin/cal

clean:
	rm -f cal

.PHONY: install uninstall clean
