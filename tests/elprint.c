/*
    Выводит elist
    etar125 Admanse 2026
*/

#include <stdio.h>
#include <stdlib.h>
#include <e1_str.h>
#include <e1_sarr.h>
#include "elist.h"

int main(int argc, char **argv) {
    if (argc != 2) { return 1; }
    FILE *f;
    char *buf;
    size_t filesize;
    str_t file = emptystr();
    char *filename = argv[1];
    f = fopen(filename, "r");
    fseek(f, 0, SEEK_END);
    filesize = ftell(f);
    rewind(f);

    buf = malloc(filesize + 1);

    fread(buf, 1, filesize, f);
    fclose(f);
    buf[filesize] = '\0';
    file = cstr_to_str(buf, false);
    elist el = elist_read(file);
    printf("файл прочитан\nвсего объектов: %zu\n", el.count);
    for (size_t i = 0; i < el.count; i++) {
        elist_obj o = el.objs[i];
        printf("--- объект %zu ---\nвсего пар: %zu\n", i, o.count);
        for (size_t k = 0; k < o.count; k++) {
            elist_pair p = o.pairs[k];
            printf("-- пара %zu --\nзначений: %zu\nимя: %s\n", k, p.count, p.key.data);
            if (p.count > 0) {
                printf("значения:\n%s\nконец значений\n", p.values.data);
            }
            free(p.key.data);
            free(p.values.data);
        }
        free(o.pairs);
    }
    free(el.objs);
    free(file.data);
    
    return 0;
}
