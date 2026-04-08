/*
    Читает список и выводит его с помощью elist_write
    etar125 Admanse 2026
*/

#include <stdio.h>
#include <stdlib.h>
#include <e1_str.h>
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
    printf("файл прочитан\n");
    str_t s = elist_write(el);
    printf("%s\n", s.data);
    free(s.data);
    
    for (size_t i = 0; i < el.count; i++) {
        elist_obj o = el.objs[i];
        for (size_t k = 0; k < o.count; k++) {
            elist_pair p = o.pairs[k];
            free(p.key.data);
            free(p.values.data);
        }
        free(o.pairs);
    }
    free(el.objs);
    free(file.data);
    
    return 0;
}
