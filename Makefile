PREFIX = $(HOME)/.local

cal: cal.c
	$(CC) -std=gnu11 -Wall -Wextra -o $@ cal.c
install: cal
	install -Dm755 cal $(PREFIX)/bin/cal
uninstall:
	rm -f $(PREFIX)/bin/cal
clean:
	rm -f cal
.PHONY: install uninstall clean
