#!/bin/bash
# build.sh
# etar125

CC=gcc
CFLAGS="-O2 -Wall -Wextra -Iinclude -fPIC -le1l"
SRC="elist"

clean () {
    rm -rf build
    rm -rf bin/*
}

objs () {
    mkdir -p build
    for src in $SRC; do
        $CC -c $CFLAGS src/$src.c -o build/$src.o
    done
}

static () {
    ar rcs bin/libelist.a build/*
    ranlib bin/libelist.a
}

shared () {
    $CC -shared build/* -o bin/libelist.so
}

tests () {
    $CC $CFLAGS build/* tests/elprint.c -o bin/elprint
    $CC $CFLAGS build/* tests/elwrite_test.c -o bin/elwrite_test
    cp tests/list* bin/
    cp tests/test.sh bin/
}

start () {
    if [ -z "$1" ] || [ "$1" = "all" ]; then
        clean
        objs
        static
        shared
        tests
    elif [ "$1" = "static" ]; then
        objs
        static
    elif [ "$1" = "shared" ]; then
        objs
        shared
    elif [ "$1" = "tests" ]; then
        objs
        tests
    elif [ "$1" = "clean" ]; then
        clean
    else
        objs
        static
        shared
    fi
}

start $1
