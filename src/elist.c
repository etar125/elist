/*
Copyright (c) 2026 etar125 Admanse

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted, provided that the above copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED “AS IS” AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <e1l.h>
#include "elist.h"

elist elist_read(char *rs, size_t rl) {
    elist ret;
    ret.objs = NULL;
    if (!rs || rl == 0) { return ret; }
    elist_pair pair, *pairlist = NULL;
    elist_obj obj, *objlist = NULL;
    pair.key = NULL;
    pair.values = sarr_empty();
    size_t paircount = 0, objcount = 0;
    char *k, *v, *s;
    size_t kl, vl, l;

    sarr f = sarr_init(rs, rl);
    if (f.offsets == NULL) { return ret; }
    
    for (size_t cur = 0; cur < f.count; cur++) {
        s = sarr_getstr(&f, cur, &l);
        #ifdef DEBUG
        printf("line %zu %zu: %s\n", cur, l, s);
        #endif
        bool started = false;
        size_t ns = 0, ne = 0, vs = 0;
        for (size_t i = 0; i < l; i++) {
            if (!started && (s[i] == ' ' || s[i] == '\t')) { continue; }
            else { started = true; }
            if (s[i] == '+' && pair.values.strs) {
                i++;
                if (i >= l) { break; }
                vl = l - i;
                v = malloc(vl + 1);
                memcpy(v, &s[i], vl);
                v[vl] = '\0';
                sarr_add(&pair.values, v, vl);
                free(v);
            } else {
                if (s[i] == '\\') {
                    i += 1;
                    if (i >= l) { break; }
                }
                ns = i;
                while (i < l && s[i] != ':') { i++; }
                if (pair.key) {
                    pairlist = realloc(pairlist, sizeof(elist_pair)*(paircount + 1));
                    pairlist[paircount++] = pair;
                    pair.key = NULL;
                    pair.values = sarr_empty();
                }
                if (s[i] == '\0' || i + 2 >= l) {
                    kl = i - ns;
                    k = malloc(kl + 1);
                    memcpy(k, &s[ns], kl);
                    k[kl] = '\0';
                    pair.key = k;
                    pair.len = kl;
                    pairlist = realloc(pairlist, sizeof(elist_pair)*(paircount + 1));
                    pairlist[paircount++] = pair;
                    pair.key = NULL;
                    pair.values = sarr_empty();
                } else {
                    ne = i;
                    vs = i + 2;
                    kl = ne - ns;
                    k = malloc(kl + 1);
                    memcpy(k, &s[ns], kl);
                    k[kl] = '\0';
                    vl = l - vs;
                    v = malloc(vl + 1);
                    memcpy(v, &s[vs], vl);
                    v[vl] = '\0';
                    pair.key = k;
                    pair.len = kl;
                    sarr_add(&pair.values, v, vl);
                    free(v);
                }
            }
            break;
        }
        if (!started) {
            if (pair.key) {
                pairlist = realloc(pairlist, sizeof(elist_pair)*(paircount + 1));
                pairlist[paircount++] = pair;
                pair.key = NULL;
                pair.values = sarr_empty();
            }
            if (paircount > 0) {
                obj.pairs = pairlist;
                obj.count = paircount;
                pairlist = NULL;
                paircount = 0;
                objlist = realloc(objlist, sizeof(elist_obj)*(objcount + 1));
                objlist[objcount++] = obj;
            }
        }
    }
    if (pair.key) {
        pairlist = realloc(pairlist, sizeof(elist_pair)*(paircount + 1));
        pairlist[paircount++] = pair;
        pair.key = NULL;
        pair.values = sarr_empty();
    }
    if (paircount > 0) {
        obj.pairs = pairlist;
        obj.count = paircount;
        pairlist = NULL;
        paircount = 0;
        objlist = realloc(objlist, sizeof(elist_obj)*(objcount + 1));
        objlist[objcount++] = obj;
    }
    if (objcount > 0) {
        ret.objs = objlist;
        ret.count = objcount;
    }
    free(f.strs);
    free(f.offsets);
    return ret;
}

char* elist_write(elist list) {
    char *ds = NULL;
    size_t asize = 0;
    size_t bsize = 0;
    elist_obj o;
    elist_pair p;
    char *t;
    size_t tl;

    #define ADD(a, b) d_append(&ds, &asize, &bsize, a, b)

    for(size_t oi = 0; oi < list.count; oi++) {
        if (oi != 0) { ADD("\n", 1); }
        o = list.objs[oi];
        for (size_t pi = 0; pi < o.count; pi++) {
            p = o.pairs[pi];
            if (p.key[0] == '+' || p.key[0] == '\\') {
                ADD("\\", 1);
            }
            ADD(p.key, p.len);
            if (p.values.count != 0) {
                ADD(": ", 2);
                t = sarr_getstr(&p.values, 0, &tl);
                ADD(t, tl);
                ADD("\n", 1);
                for (size_t i = 0; i < p.values.count; i++) {
                    ADD("+", 1);
                    t = sarr_getstr(&p.values, i, &tl);
                    ADD(t, tl);
                    ADD("\n", 1);
                }
            } else { ADD("\n", 1); }
        }
    }
    char *ret = d_shrink(ds, asize, bsize);
    free(ds);
    return ret;
}
