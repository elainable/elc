# elc

A small C-like language that compiles to C.
The compiler is written in elc and compiles itself.

## Build

```
make          # build/elcc (compiler) and build/elcs (language server)
make elcc     # only the compiler
make lsp      # only the language server
make units    # both again from a .c and .h per #header, checked against the seed
```

Needs: make and tcc (or `make CC=gcc`). The C is plain C99, built with `-std=c99` and
`-D_XOPEN_SOURCE=700` for the POSIX funcs (`realpath`, `strdup`, ...).

`build/elcc.c` is the compiler as C, the seed. `make elcc` builds the compiler with it,
then lets the compiler build itself twice more. Only when the last two give the same C
(a fixed point) are the seed and `build/elcc` replaced; else the seed is kept. Commit the
seed with the sources, so a checkout can always build itself.

## Use

```
./build/elcc file.elc out.c
tcc out.c -o out
```

The library is found with `ELCL_PATH`, else `../elc_library` next to the file's folder.

With a folder, each `#header "x.h"` file and the files with `#module "./x.elc"` become `x.c` and
`x.h`, so C can include them too. `static` funcs stay out of the `.h`. `make units` builds
the compiler this way.

```
./build/elcc file.elc out/
tcc out/*.c -o out/app
```

## Example

```
#header "vector.h"
#include <stdio.h>

struct Vector2
{
    int x;
    int y;
}

func Vector2::add(Vector2 self, Vector2 other) -> Vector2
{
    return Vector2 {
        .x = self.x + other.x,
        .y = self.y + other.y,
    };
}

func main() -> int
{
    Vector2 a = Vector2 { .x = 1, .y = 2 };
    Vector2 b = Vector2::add(a, Vector2 { .x = 3, .y = 4 });

    printf("%d %d\n", b.x, b.y);

    return 0;
}
```

## Syntax

- `#header "x.h"` starts a file that becomes `x.c` and `x.h`; `#module "./x.elc"` is part
  of that file's unit.
- `#include "./a.elc"`, `#include elcl::{String}`, `#include <stdio.h>`.
- `#define NAME(a) text`, `#inline { C }`, `inline { C }` as a func body, and
  `inline { C expression }` as a value. A `{ }` block is a statement, not a value.
- `struct`, `union`, `enum`, `typedef T Name;`, `typedef Ptr<T> List<T>;`, `func A::b<T>(T x) -> T`, `static func`.
- In a struct, `union { T ok; E err; };` lets `r.ok` read the union; as C99 has no
  nameless unions, C gets a field `anon_1` and `r.anon_1.ok`. With a name,
  `union { ... } value;` is read as `r.value.ok`. `struct { ... }` works the same.
- `if`/`else`, `while`, `for (;;)`, `break`, `continue`, `return`; `+ - * / %`, comparisons,
  `&& || !`, `& *` on pointers, `a ? b : c`; `.` also reads through pointers.

## C headers

`#include <stdio.h>` goes to the C output as it is; elc does not read the header. In a
program that includes a C header, names elc does not know are left to C, which checks them:
`printf(...)`, `EOF`, `MAX(a, b)`, `FILE*`, `size_t`. C types are written as in C:
`unsigned long`, `struct tm*`. Raw C still goes in `inline { }`.
The C output only has the headers you `#include`, so `inline { }` code needs them too.

`#define SQUARE(x) ((x) * (x))` in elc goes to the C output as it is; the rest of the
line is C, and a `\` at the end goes on to the next line. `a > b ? a : b` works like C.
`typedef Ptr<Decl> Decls;` names a type, and `typedef Ptr<T> List<T>;` a generic one;
both are written to C as the type they name.

## Files

- `elc_compiler/`: elcc, the compiler (lexer, parser, eval, transpiler)
- `elc_library/`: elcl, the library (`Ptr`, `Dynarr`, `String`, `Mem`, `Maybe`, `Buf`, `Result`, `File`, `Path`, `C` with `c_string`)
- `elc_lsp/`: elcs, the language server (errors, completion, go to definition, hover, references, symbols, signature help)
- `elc_vim/`: syntax highlighting for Vim and Neovim

## Neovim

`.nvim.lua` turns on the syntax highlighting and the language server.
Run `:trust .nvim.lua` once, then `make`.

## License

Copyright (C) 2026 yaejunim@gmail.com

elc is free software, licensed under the
GNU Lesser General Public License version 2.1 or (at your option) any later version.
See [LICENSE](LICENSE).
