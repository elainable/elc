# elc

A small C-like language that compiles to C.
The compiler is written in elc and compiles itself.

## Build

```
make          # build/elcc (compiler) and build/elcs (language server)
make elcc     # only the compiler
make lsp      # only the language server
```

Needs: make and tcc (or `make CC=gcc`).

`build/elcc.c` is the compiler as C. It is the seed for the first build, keep it.

## Use

```
./build/elcc file.elc out.c
tcc out.c -o out
```

The library is found with `ELCL_PATH`, else `../elc_library` next to the file's folder.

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

## C headers

`#include <stdio.h>` reads the header with `cpp`, so its funcs, types, globals and
`#define` numbers can be used and are type checked: `printf`, `FILE*`, `size_t`, `EOF`.
`ELC_CPP` picks another preprocessor. Raw C still goes in `inline { }`.

## Files

- `elc_compiler/`: elcc, the compiler (lexer, parser, eval, transpiler)
- `elc_library/`: elcl, the library (`Ptr`, `String`, `Mem`, `Maybe`, `Buf`, `File`, `Path`)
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
