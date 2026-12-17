# tcc when there is one, else the system cc
CC := $(shell command -v tcc >/dev/null 2>&1 && echo tcc || echo cc)
CFLAGS = -std=c99 -D_XOPEN_SOURCE=700 -Wall -Wno-unused-function -Wno-unused-variable
# what people run (the LSP on every edit, the installed elcc) is built optimized: about
# twice as fast as tcc's code; the boot stages stay on CC, quick to build
OPTCC := $(shell command -v cc >/dev/null 2>&1 && echo cc || echo $(CC))
OPTFLAGS = $(CFLAGS) -O2
BOOT = build/boot

# make install PREFIX=~/.local; DESTDIR for packaging
PREFIX = /usr/local
SHARE = $(PREFIX)/share/elc

.PHONY: all elcc lsp units test install install-lib uninstall clean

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
	$(OPTCC) $(OPTFLAGS) build/elcs.c -o build/elcs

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

# elc_tests/x.elc must print x.out, or fail with the errors in x.err; see elc_tests/run.sh
test: elcc
	CC="$(CC)" CFLAGS="$(CFLAGS)" sh elc_tests/run.sh

# built from the seeds, so no bootstrap runs as root; the installed elcc and elcs find
# the library in SHARE when a file has no elc_library next to its folder
# from the committed build/elcc.c and build/elcs.c: only a C compiler is needed, and
# sudo make install writes nothing into build/
DEFAULTS = -DELCL_DEFAULT='"$(SHARE)/elc_library"' -DELCP_DEFAULT='"$(SHARE)/elc_prelude"' \
	-DELCM_DEFAULT='"$(SHARE)/elc_modules"'

# the compiler with its prelude, the library, the vim files; elc_modules is where other
# projects put the modules an #import <x.elc> finds
install: install-lib
	mkdir -p $(DESTDIR)$(PREFIX)/bin $(DESTDIR)$(SHARE)/elc_prelude $(DESTDIR)$(SHARE)/vim \
		$(DESTDIR)$(SHARE)/elc_modules
	$(OPTCC) $(OPTFLAGS) $(DEFAULTS) build/elcc.c -o $(DESTDIR)$(PREFIX)/bin/elcc
	$(OPTCC) $(OPTFLAGS) $(DEFAULTS) build/elcs.c -o $(DESTDIR)$(PREFIX)/bin/elcs
	cp elc_prelude/*.elc $(DESTDIR)$(SHARE)/elc_prelude/
	cp -R elc_vim/. $(DESTDIR)$(SHARE)/vim/

# only the library: it changes without the compiler, so no compiler is built
install-lib:
	mkdir -p $(DESTDIR)$(SHARE)/elc_library
	rm -f $(DESTDIR)$(SHARE)/elc_library/*.elc
	cp elc_library/*.elc $(DESTDIR)$(SHARE)/elc_library/

# the modules of other projects stay
uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/elcc $(DESTDIR)$(PREFIX)/bin/elcs
	rm -rf $(DESTDIR)$(SHARE)/elc_library $(DESTDIR)$(SHARE)/elc_prelude $(DESTDIR)$(SHARE)/vim

clean:
	rm -f build/elcc build/elcs build/elcs.c
	rm -rf $(BOOT) build/units build/tests
