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

With `-g`, each statement gets a `#line` for its `.elc` line, so C errors, gdb and
valgrind point at the `.elc` source: `./build/elcc -g file.elc out.c && gcc -g out.c`.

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
- Traits, checked and then called straight, with no func pointers in C:
  `trait Hash<Self> { func hash(Self self) -> int; }` lists funcs, `impl Hash for
  String::hash(String self) -> int { ... }` is the func `String::hash`, checked against the
  trait (a type impls it once it has all its funcs), and in `func f<K: Hash + Eq>(K key)`,
  `K::hash(key)` is `String_hash(key)` in the copy for `K = String`.
- Type args can be left out when the args give them: `HashMap::set(&ages, key, 30)` is
  `HashMap::set::<String, int>(...)`; one no param uses must be written, `Dynarr::new::<int>()`.
- Bounds on a struct too: with `struct HashMap<K: Hash + Eq, V>`, `HashMap<long, int>` is an
  error where it is written when `long` does not impl `Hash` and `Eq`.
- `x[i]` on a struct that impls the elcl trait `Index` (`func at(Self self, int i) -> T*`)
  is `(*Dynarr_at_int(x, i))` in C, so `x[i] = v` and `&x[i]` work as on an array; elcl's
  `Dynarr` and `Slice` impl it. A generic type is written `impl Index for Dynarr::at<T>(...)`.
- `defer free(p);` or `defer { ... }` runs when its block is left: at its end, or at a
  `return`, `break` or `continue` that leaves it; the last one first. A `return x` gets x
  before the defers run. In C each way out gets a copy of the code; a defer cannot `return`.
- `if`/`else`, `while`, `for (int i = 0; i < n; i++)`, `switch`/`case`/`default`, `break`,
  `continue`, `return`; `+ - * / %`, `++ --`, `+= -= *= /= %=`, comparisons, `&& || !`,
  bits `& | ^ ~ << >>` and `&= |= ^= <<= >>=` with C's precedence, `0xff`, `10u`, `1L`,
  `a ? b : c`, `(T)x`, `sizeof(T)`, `sizeof(x)`.
- Pointers: `&x`, `*p`, `p[i]`, `p + n`, `n + p`, `p - n`, `p - q` (a `long`); `.` also reads
  through pointers.
- Globals at the top level: `int count = 0;`, `static int hidden;`.
- `const` as in C: `const char* s`, `const int LIMIT = 3;`; a `char*` goes where a `const char*`
  is, not the other way, and a const value cannot be changed.
- Func pointers: `func(int, int) -> int op = add;`, `typedef func(Event*) Handler;`, a field
  `func(Button*) click;`, called as `op(1, 2)` and `b.click(&b)`; their args are checked.
- Arrays as in C: `int counts[16];`, `char name[32];` in a struct, `int grid[2][3];`,
  `int primes[] = { 2, 3, 5 };`; an array is read as a pointer to its first value.

## C headers

`#include <stdio.h>` reads the header with elc's own C preprocessor (no `cpp` is run), so
its funcs, types, globals and macros are known and checked: `printf(...)`, `FILE*`,
`size_t`, `struct tm*`, `EOF`, `MAX(a, b)`. It looks in `$ELC_INCLUDE` (folders split by
`:`), else in gcc's folder, `/usr/local/include` and `/usr/include`, as C99 on 64-bit Linux.
A name it still does not know is left to C. C types are written as in C: `unsigned long`,
`struct tm*`. Raw C still goes in `inline { }`; the C output only has the headers you
`#include`, so `inline { }` code needs them too.

`#define SQUARE(x) ((x) * (x))` in elc goes to the C output as it is; the rest of the
line is C, and a `\` at the end goes on to the next line. `a > b ? a : b` works like C.
`typedef Ptr<Decl> Decls;` names a type, and `typedef Ptr<T> List<T>;` a generic one;
both are written to C as the type they name.

## Files

- `elc_compiler/`: elcc, the compiler (lexer, parser, eval, transpiler)
- `elc_library/`: elcl, the library (`Mem` with `Ptr` and `Addr`, `Dynarr`, `Slice`, `Arr`, `List`, `HashMap` with the traits `Hash` and `Eq`, `Index`, `String`, `Maybe`, `Buf`, `Result`, `File`, `Path`, `C` with `c_string`)
- `elc_lsp/`: elcs, the language server (errors, completion, go to definition, hover, references, symbols, signature help)
- `elc_vim/`: syntax highlighting for Vim and Neovim

## Neovim

`.nvim.lua` turns on the syntax highlighting and the language server.
Run `:trust .nvim.lua` once, then `make`.

The language server has diagnostics, hover, go to definition, completion, signature help,
document symbols and semantic tokens, also for names from C headers; references and rename
look in every `.elc` file of the editor's workspace folders (else the open file's folder),
leaving out `build` and hidden folders, and in the files the open one includes.

## License

Copyright (C) 2026 yaejunim@gmail.com

elc is free software, licensed under the
GNU Lesser General Public License version 2.1 or (at your option) any later version.
See [LICENSE](LICENSE).
