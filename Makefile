CC = tcc
CFLAGS = -std=c99 -D_XOPEN_SOURCE=700 -Wall -Wno-unused-function -Wno-unused-variable
BOOT = build/boot

.PHONY: all elcc lsp units clean

all: elcc lsp

# The seed build/elcc.c makes a compiler, which builds the compiler from the sources (1).
# That one builds it again (2), and that one again (3). 2 and 3 must be the same C: then
# the compiler builds itself the same way, and only then the seed and build/elcc are replaced.
elcc:
	mkdir -p $(BOOT)
	$(CC) $(CFLAGS) build/elcc.c -o $(BOOT)/elcc0
	$(BOOT)/elcc0 elc_compiler/elcc_main.elc $(BOOT)/elcc1.c
	$(CC) $(CFLAGS) $(BOOT)/elcc1.c -o $(BOOT)/elcc1
	$(BOOT)/elcc1 elc_compiler/elcc_main.elc $(BOOT)/elcc2.c
	$(CC) $(CFLAGS) $(BOOT)/elcc2.c -o $(BOOT)/elcc2
	$(BOOT)/elcc2 elc_compiler/elcc_main.elc $(BOOT)/elcc3.c
	@cmp -s $(BOOT)/elcc2.c $(BOOT)/elcc3.c \
		|| (echo "boot: stage 2 and 3 differ, the seed is kept"; exit 1)
	cp $(BOOT)/elcc3.c build/elcc.c
	cp $(BOOT)/elcc2 build/elcc
	@echo "boot: fixed point, build/elcc.c updated"

lsp: elcc
	build/elcc elc_lsp/elcs.elc build/elcs.c
	$(CC) $(CFLAGS) build/elcs.c -o build/elcs

# a .c and .h for each #header, built and linked like C; it must build the same compiler
units: elcc
	mkdir -p build/units
	build/elcc elc_compiler/elcc_main.elc build/units/elcc/
	$(CC) $(CFLAGS) build/units/elcc/*.c -o build/units/elcc/elcc
	build/units/elcc/elcc elc_compiler/elcc_main.elc $(BOOT)/units.c
	@cmp -s $(BOOT)/units.c build/elcc.c \
		|| (echo "units: the compiler built from units makes other C"; exit 1)
	build/elcc elc_lsp/elcs.elc build/units/elcs/
	$(CC) $(CFLAGS) build/units/elcs/*.c -o build/units/elcs/elcs
	@echo "units: same as the seed"

clean:
	rm -f build/elcc build/elcs build/elcs.c
	rm -rf $(BOOT) build/units
