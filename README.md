# elc

A C-like language that compiles to plain C99. The compiler is written in elc.

## Build

```
make                          # build/elcc (compiler), build/elcs (language server)
make test                     # elc_tests/
make units                    # build again as a .c and .h per #header, check it
sudo make install             # elcc, elcs, the prelude and the library in /usr/local
sudo make install-lib         # only the library: no compiler is built
make install PREFIX=~/.local  # no sudo; ~/.local/bin in PATH
make uninstall                # same PREFIX
```

Needs make and tcc, else cc (`make CC=gcc` to choose). `make install` needs only a C compiler. `build/elcc.c` is the seed: commit it with the sources.

## Use

```
elcc file.elc out.c           # one C file
elcc file.elc out             # out.h and out.c: C files can #include "out.h" and link out.c
elcc file.elc out/            # a .c and .h per #header
elcc -g file.elc out.c        # with #line: gdb and C errors show .elc lines
elcc -I dir file.elc out.c    # C headers in dir too: $(pkg-config --cflags-only-I x)
elcc -D NAME=1 file.elc out.c # a macro for the C headers elc reads; give cc the same -D
elcc run file.elc a b         # build with #line in a temporary folder and run with a b
elcc run $(pkg-config --cflags --libs x) file.elc
elcc --version
```

`elcc run` builds with `$CC`, else tcc, else cc, and exits with the program's code. `-I` and `-D` before the file are read by elcc and given to the C compiler; other flags (`-lm`, `-O2`, `-pthread`) go to the C compiler only, and the flags of `#link` and `#pkg` after them.

Prelude: `Maybe` and `Result`, the types `<-` and `?` use. Every file sees them with no
`#include`; they go with the compiler. `ELCP_PATH`, else `../elc_prelude`, else the installed one.
Library: `ELCL_PATH`, else `../elc_library`, else the installed one. It changes on its own:
`make install-lib` puts a new one in place for the installed compiler.
Language server: `-I` lines of the nearest `compile_flags.txt`, as clangd reads them.
Docs: the `//` (or C `/* */`) comment right above a declaration, as markdown in hover, completion and signature help.

## Example

```c
#include <stdio.h>
#include <elcl/hashmap.elc>
#include <elcl/string.elc>
#include <elcl/buf.elc>
#include <elcl/show.elc>

struct Point
{
    int x;
    int y;
}

impl Show for Point::show(Point self, Buf* out)
{
    Buf::addf(out, "(%d, %d)", self.x, self.y);
}

func main() -> int
{
    HashMap<String, Point> places = HashMap<String, Point> {};

    defer HashMap::free(&places);

    HashMap::set(&places, String::from_c("home"), Point { .x = 1, .y = 2 });
    Show::print(HashMap::get(&places, String::from_c("home")).value);

    return 0;
}
```

## Syntax

| | |
|---|---|
| Files | `#header "x.h"`, `#module "./x.elc"`, `#include "./a.elc"`, `#include <elcl/string.elc>`, `#include <stdio.h>`, `#import x <x/x.elc>` |
| Namespaces | `#import rl <raylib.h>`, `#import search "./search.elc"`: their names only as `rl::InitWindow`, `search::Point::add`, `search::Bout::KO`; in C `search_Point_add`, a C name stays as it is. `#import search::{Point, Bout} "./search.elc"` also lets `Point` and `Bout` be used without `search::`. The `"./"` files an imported file includes are in its namespace too, as one module; its own `#import`s are seen only in it. A file is in one namespace |
| Macros | `#macro CODE(c) Utf8::peek(String::from_c(#c))`, `#macro Maybe::early_yield(m) (m)?`: elc text, elc expands it to an expression where it is used (`#x`, `a ## b`, `...` and `__VA_ARGS__`); C never sees it. `#define` text is C: an elc path like `Utf8::peek` in it is an error |
| C | `#define SQ(x) ((x) * (x))`, `#inline { C }`, `inline { C }` as a body or value, `va_arg(args, char*)` |
| In a block | `#ifdef X` / `#if` / `#elif` / `#else` / `#endif`, `#define`, `#undef`: to C as they are, C picks the branch; `#inline { C }` |
| Libraries | `#link "m"` (cc `-lm`), `#pkg "alsa"` (`pkg-config --cflags --libs alsa`: its `-I` and `-D` for the C headers after it) |
| Types | `struct`, `union`, `enum`, `typedef T Name;`, `typedef char Name[5];`, `const`, `int a[3]`, `func(int) -> int f` |
| Funcs | `func Point::add(Point a, Point b) -> Point`, `static func`, `func f(char* fmt, ...)` |
| Lambdas | `Maybe::map(m, func (int x) -> int { return x * 2; })`, `func (int i) { ... }`: a static func of its own (`main_lambda_1` in C), so it sees no locals around it |
| `$` | `Jamo::fusion $ Translate::jamo $ token.jamo?` is `Jamo::fusion(Translate::jamo(token.jamo?))`: as in Haskell, looser than all but `=`, read from the right |
| Generics | `func Dynarr::push<T>(...)`, `struct Pair<A, B>`, `Dynarr::push(&d, 1)` (type args found), `return Maybe::nothing();` (from where it goes) |
| Traits | `trait Hash<Self> { func hash(Self self) -> int; }`, `impl Hash for Point::hash(...)`, `<K: Hash + Eq>`, `K::hash(key)` |
| Index | `d[i]` on a struct that impls `Index` |
| Control | `if`, `while`, `for`, `switch`, `break`, `continue`, `return`, `defer`, `do` |
| `?` | `int c = Stream::next(&s)?;`: the value of a `Maybe` / `Result`, or return its `Nothing` / `Fail` (defers run). `Maybe::early_yield(m)` and `Result::early_yield(r)` are `m?` and `r?` with a name |
| `if` with `<-` | `if (int c <- Stream::next(&s)) { ... } else { ... }` (`?=` is the older spelling): the body runs with the value, `else` when there is none; `c` is only in the body. `if (int c = v)` is as C++: the body runs when `c` is not 0, and a `?` in `v` returns as anywhere |
| `do` | `Maybe<User> u = do { int id <- find(name); Row row <- query(db, id); -> User::from(row); };`: a `Nothing` / `Fail` of a `<-` is what `u` gets and the block is left, `-> v` (or `yield v`) gives `Maybe::just(v)` / `Result::success(v)`. In `T x = do`, `x = do`, `return do` and as a func body like `inline`: `func f() -> Maybe<T> do { ... }`; it ends with a `->`, a func body may end with a `return` too. Locals around it are seen; `?` and `return` leave the func. A `Maybe` in a `Result` one: `Maybe::or_fail(m, error)`. No `<-` or `->` in a loop or `switch` in it, no `defer`; `break` and `continue` only in its loops |
| `->` and `<-` in a func | outside a `do`, `-> v` returns from the func (wrapped in `Maybe::just` / `Result::success` when the func gives one) and `T x <- m;` returns its `Nothing` / `Fail`; defers run. So both leave the nearest of: an `if`'s `<-`, a `do`, the func |
| Ops | as in C, with `& \| ^ ~ << >>`, `a ? b : c`, `(T)x`, `sizeof`, `p - q` |

- No `->`: `.` reads through pointers.
- `union { T ok; E err; };` in a struct: read as `r.ok`.
- `defer` runs when its block is left, last first; `return x` gets `x` before.
- Traits are static: `K::hash(key)` is `String_hash(key)` in C; `Show::show(3, &out)` is `int_show(3, &out)`.
- A `"..."` format is checked against its args: `printf`, `Buf::addf`, `String::format`, any `func f(char* format, ...)`.
- `#include <stdio.h>` is read by elc itself, so C funcs, types and macros are checked.
  Headers: `-I` dirs, then `$ELC_INCLUDE`, else gcc's, `/usr/local/include`, `/usr/include`.

## Library

`#include <elcl/name.elc>`, or `#import NAME <elcl/name.elc>` for `NAME::X`. For the rest, use C headers.
Other elc modules are found the same way in `$ELCM_PATH`, `~/.local/share/elc/elc_modules`, then the installed `elc_modules`.

| | |
|---|---|
| Traits | `Hash`, `Eq`, `Ord`, `Show`, `Index` (for `int`, `long`, `char`, `double`, `String`), `Stream` |
| `Slice<T>` | `of`, `sub`, `sort`, `search`, `find`, `has`, `fill`, `reverse`, `copy` |
| `Dynarr<T>` | `push`, `pop`, `last`, `insert`, `remove`, `swap_remove`, `extend`, `reserve`, `clone`, `clear`, `slice`, `free` |
| `HashMap<K, V>` | `set`, `get`, `has`, `remove`, `clear`, `free` |
| `HashSet<K>` | `add`, `has`, `remove`, `free` |
| `List<T>` | `push`, `unshift`, `insert`, `remove`, `pop`, `shift`, `free` |
| `String` | `format` (printf, a new one), `find`, `sub`, `trim`, `cut` (up to a `char`), `is`, `is_any`, `starts`, `ends`, `dup`, `to_long`, `to_double`, `to_c` |
| `Buf` | `add`, `addf` (printf), `text`, `clear`, `free` |
| `Stream` | `next`, `peek` (`Nothing` at the end), `more`, `eat`; for a `String`'s code points, or `from` to keep `at` |
| `Utf8` | `Utf8Code` (a code point, an `int`), `next`, `prev` (one off a `String`, -1 if bad), `peek`, `add`, `encode` (for `%s`), `encode_out`, `first` (into a `Utf8Char`), `clean` (to a `Buf`), `size`, `count`, `valid`, `offset`, `sub` |
| `Mem` | `alloc`, `box`, `free` (malloc) |
| `Alloc` | where memory comes from: `.alloc` of `Dynarr`, `HashMap`, `Buf`, `List`; `Alloc {}` is malloc |
| `Arena` | `alloc`, `bytes`, `as_alloc`, `mark`, `reset`, `free` |
| `Pool<T>` | `alloc`, `release`, `free`: one type, freed one by one |
| `Maybe<T>` | `just`, `nothing`, `has`, `or` (a fallback), `map`, `then` (`f` gives a `Maybe`), `or_fail` (to a `Result`) |
| `Result<T, E>` | `success`, `fail`, `is_success`, `is_fail`, `or`, `map`, `then` (`f` gives a `Result`), `unwrap` (to a `Maybe`) |
| Also | `File`, `Path` |

## Files

```
elc_compiler/   elcc, the compiler
elc_library/    elcl, the library
elc_lsp/        elcs, the language server
elc_vim/        Vim syntax
elc_tests/      x.elc prints x.out, or fails with x.err
```

Neovim: `:trust .nvim.lua` once, then `make`.

## Bootstrap

The compiler is written in elc. So who compiled the first one?

| Stage | Compiler | Output |
|---|---|---|
| 0 | an LLM, reading `.elc` and writing C by hand | the first `build/elcc.c` |
| 1 | the seed | a compiler from the sources |
| 2, 3 | the last stage | `elcc.c`, twice: `make` checks they match |

The first elc compiler was a chatbot. `build/elcc.c` is its great-grandchild.

## License

Copyright (C) 2026 yaejunim@gmail.com

LGPL 2.1 or later. See [LICENSE](LICENSE).
