CC = tcc
CFLAGS = -Wall -Wno-unused-function -Wno-unused-variable

.PHONY: all elcc lsp clean

all: elcc lsp

build/elcc: build/elcc.c
	$(CC) $(CFLAGS) build/elcc.c -o build/elcc

elcc: build/elcc
	build/elcc elc_compiler/elcc_main.elc build/new.c
	$(CC) $(CFLAGS) build/new.c -o build/new
	build/new elc_compiler/elcc_main.elc build/new.c
	mv build/new.c build/elcc.c
	mv build/new build/elcc

lsp: elcc
	build/elcc elc_lsp/elcs.elc build/elcs.c
	$(CC) $(CFLAGS) build/elcs.c -o build/elcs

clean:
	rm -f build/elcs build/elcs.c build/new build/new.c
