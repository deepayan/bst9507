# Top-level Makefile for Othello Ports (Native ncurses & WebAssembly)

.PHONY: all native web clean

all: native web

native:
	$(MAKE) -C native

web:
	$(MAKE) -C web

clean:
	$(MAKE) -C native clean
	$(MAKE) -C web clean
