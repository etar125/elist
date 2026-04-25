/*
    Выводит elist
    etar125 Admanse 2026
*/

#include <stdio.h>
#include <stdlib.h>
#include <e1l.h>
#include "elist.h"

int main(int argc, char **argv) {
    if (argc != 2) { return 1; }
    FILE *f;
    char *buf;
    size_t filesize;
    char *filename = argv[1];
    f = fopen(filename, "r");
    fseek(f, 0, SEEK_END);
    filesize = ftell(f);
    rewind(f);

    buf = malloc(filesize + 1);

    fread(buf, 1, filesize, f);
    fclose(f);
    buf[filesize] = '\0';
    elist el = elist_read(buf, filesize);
    printf("файл прочитан\nвсего объектов: %zu\n", el.count);
    for (size_t i = 0; i < el.count; i++) {
        elist_obj o = el.objs[i];
        printf("--- объект %zu ---\nвсего пар: %zu\n", i, o.count);
        for (size_t k = 0; k < o.count; k++) {
            elist_pair p = o.pairs[k];
            printf("-- пара %zu --\nзначений: %zu\nимя: %s\n", k, p.values.count, p.key);
            if (p.values.count > 0) {
                puts("значения:");
                for (size_t a = 0; a < p.values.count; a++) {
                    printf("%s\n", sarr_getstr(&p.values, a, NULL));
                }
                puts("конец значений");
            }
            free(p.key);
            free(p.values.strs);
            free(p.values.offsets);
        }
        free(o.pairs);
    }
    free(el.objs);
    free(buf);
    
    return 0;
}
