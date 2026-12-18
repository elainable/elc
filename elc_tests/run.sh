#!/bin/sh
# make test: each elc_tests/x.elc is built with build/elcc and run; its output must be x.out,
# and the same with elcc -g. When there is an x.err, elcc must fail with those errors,
# written without the file name (`5:3: error: ...`), so a test can be renamed. C headers of
# the tests are in this folder, as <c/x.h>.
cd "$(dirname "$0")" || exit 1

CC=${CC:-tcc}
OUT=../build/tests
ELCL_PATH=../elc_library
# the #import <x.elc> of the tests
ELCM_PATH=./modules
export ELCL_PATH ELCM_PATH

mkdir -p "$OUT"
passed=0
failed=0

# same file contents, else show how they differ
same()
{
    if cmp -s "$1" "$2"
    then
        return 0
    fi

    diff "$1" "$2" | head -10

    return 1
}

errors()
{
    ../build/elcc -I . "$1.elc" "$OUT/$1.c" 2>&1 | sed "s|^$1.elc:||" > "$OUT/$1.got"
    same "$1.err" "$OUT/$1.got"
}

runs()
{
    ../build/elcc -I . "$1.elc" "$OUT/$1.c" \
        && $CC $CFLAGS -I . "$OUT/$1.c" -o "$OUT/$1" \
        && "$OUT/$1" > "$OUT/$1.got" \
        && same "$1.out" "$OUT/$1.got" \
        && ../build/elcc -I . -g "$1.elc" "$OUT/$1.g.c" \
        && $CC $CFLAGS -I . "$OUT/$1.g.c" -o "$OUT/$1.g" \
        && "$OUT/$1.g" > "$OUT/$1.g.got" \
        && same "$1.out" "$OUT/$1.g.got"
}

for src in *.elc
do
    name=${src%.elc}

    if [ -f "$name.err" ]
    then
        errors "$name"
    else
        runs "$name"
    fi

    if [ $? -eq 0 ]
    then
        passed=$((passed + 1))
    else
        failed=$((failed + 1))
        echo "test: $name failed"
    fi
done

echo "test: $passed passed, $failed failed"
[ $failed -eq 0 ]
