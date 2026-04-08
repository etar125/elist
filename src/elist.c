/*
Copyright (c) 2026 etar125 Admanse

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted, provided that the above copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED “AS IS” AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <e1_str.h>
#include <e1_dstr.h>
#include <e1_sarr.h>
#include "elist.h"

elist elist_read(str_t str) {
    elist r;
    r.objs = NULL;
    if (!str.data || str.size == 0) { return r; }
    elist_pair p, *pl = NULL;
    p.key.data = NULL;
    elist_obj o, *ol = NULL;
    o.pairs = NULL;
    size_t pc = 0, oc = 0;
    
    str_t ln;
    size_t lns = sarr_count(&str), cur = 0;
    //size_t lasti = 0;
    for (; cur < lns; cur++) {
        ln = sarr_getdup(&str, cur);
        #ifdef DEBUG
        printf("line %zu: %s\n", cur, ln.data);
        #endif
        bool started = false;
        size_t ns = 0, ne = 0, vs = 0;
        #define dat ln.data
        for (size_t i = 0; i < ln.size; i++) {
            if (!started && (dat[i] == ' ' || dat[i] == '\t')) { continue; }
            else { started = true; }
            if (dat[i] == '+') {
                i++;
                if (i >= ln.size) { break; }
                str_t v;
                // value
                v.size = ln.size - i;
                v.data = malloc(v.size + 1);
                memcpy(v.data, &dat[i], v.size);
                v.data[v.size] = '\0';
                // pair
                sarr_add(&p.values, &v);
                free(v.data);
                p.count++;
            } else {
                if (dat[i] == '\\') {
                    i += 1;
                    if (i >= ln.size) { break; }
                }
                ns = i;
                while (i < ln.size && dat[i] != ':') { i++; }
                if (dat[i] == '\0' || i + 2 >= ln.size) {
                    str_t k;
                    // key
                    k.size = i - ns;
                    k.data = malloc(k.size + 1);
                    memcpy(k.data, &dat[ns], k.size);
                    k.data[k.size] = '\0';
                    // pair
                    p.key = k;
                    p.values = emptystr();
                    p.count = 0;
                    pl = realloc(pl, sizeof(elist_pair)*(pc + 1));
                    pl[pc++] = p;
                    p.key = emptystr();
                } else {
                    // добавить в список предыдущую пару
                    if (p.key.data) {
                        pl = realloc(pl, sizeof(elist_pair)*(pc + 1));
                        pl[pc++] = p;
                        p.key = emptystr();
                    }
                    ne = i;
                    vs = i + 2;
                    // key
                    str_t k, v;
                    k.size = ne - ns;
                    k.data = malloc(k.size + 1);
                    memcpy(k.data, &dat[ns], k.size);
                    k.data[k.size] = '\0';
                    // value
                    v.size = ln.size - vs;
                    v.data = malloc(v.size + 1);
                    memcpy(v.data, &dat[vs], v.size);
                    v.data[v.size] = '\0';
                    // pair
                    p.key = k;
                    p.values = v;
                    p.count = 1;
                    //lasti = vs;
                }
            }
            break;
        }
        if (!started) {
            // первым делом заканчиваем последнюю пару
            if (p.key.data) {
                pc++;
                pl = realloc(pl, sizeof(elist_pair)*(pc));
                pl[pc - 1] = p;
                p.key = emptystr();
            }
            if (pc > 0) { 
                // теперь составляем obj
                o.pairs = pl;
                o.count = pc;
                pl = NULL;
                pc = 0;
                // добавляем его в список
                ol = realloc(ol, sizeof(elist_obj)*(oc + 1));
                ol[oc++] = o;
            }
        }
        free(ln.data);
    }
    // аналогично if !started
    // первым делом заканчиваем последнюю пару
    if (p.key.data) {
        pl = realloc(pl, sizeof(elist_pair)*(pc + 1));
        pl[pc++] = p;
        p.key = emptystr();
    }
    if (pc > 0) {
        // теперь составляем obj
        o.pairs = pl;
        o.count = pc;
        pl = NULL;
        // добавляем его в список
        ol = realloc(ol, sizeof(elist_obj)*(oc + 1));
        ol[oc++] = o;
    }
    if (oc > 0) {
        // теперь составляем elist
        r.objs = ol;
        r.count = oc;
    }
    
    return r;
}

str_t elist_write(elist list) {
    dstr_t out = emptydstr();
    elist_obj o;
    elist_pair p;
    str_t t;
    
    for (size_t oi = 0; oi < list.count; oi++) {
        if (oi != 0) { d_addch(&out, '\n'); }
        o = list.objs[oi];
        for (size_t pi = 0; pi < o.count; pi++) {
            p = o.pairs[pi];
            if (p.key.data[0] == '+' || p.key.data[0] == '\\') {
                d_addch(&out, '\\');
            }
            d_addstr(&out, &p.key);
            if (p.count != 0) {
                d_addcstr(&out, ": ");
                t = sarr_getdup(&p.values, 0);
                d_addstr(&out, &t);
                free(t.data);
                d_addch(&out, '\n');
                for (size_t i = 1; i < p.count; i++) {
                    d_addch(&out, '+');
                    t = sarr_getdup(&p.values, i);
                    d_addstr(&out, &t);
                    free(t.data);
                    d_addch(&out, '\n');
                }
            } else { d_addch(&out, '\n'); }
        }
    }
    
    return dstr_to_str(&out, true);
}
