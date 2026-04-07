/*
Copyright (c) 2026 etar125 Admanse

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted, provided that the above copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED “AS IS” AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/

#ifndef ELIST_H_
#define ELIST_H_

#include <stdio.h>
#include <e1_str.h>

typedef struct {
    str_t key;
    str_t values;
    size_t count;
} elist_pair;

typedef struct {
    elist_pair *pairs;
    size_t count;
} elist_obj;

typedef struct {
    elist_obj *objs;
    size_t count;
} elist;

elist elist_read(str_t str);
str_t elist_write(elist list);

elist elist_readbin(str_t bin);
str_t elist_writebin(elist list);

int elist_print(elist list, FILE out);

#endif
