EMCC ?= emcc
CFLAGS ?= -sASYNCIFY -Wall

all: othello.js othello.html

othello.js: othello.c curses.h
	$(EMCC) othello.c $(CFLAGS) -O2 -o othello.js

othello.html: othello.c curses.h
	$(EMCC) othello.c $(CFLAGS) -O0 -o othello.html

serve: all
	@echo "Serving Othello WebAssembly on http://localhost:8080/index.html ..."
	python3 -m http.server 8080

clean:
	rm -f othello.js othello.wasm othello.html

.PHONY: all clean serve
