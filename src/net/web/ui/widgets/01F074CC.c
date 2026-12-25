/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Entry {
    void *obj;
    s32 name;
} Entry;

typedef struct Table {
    Entry e[8];
} Table;

/* Empties the eight slots of the table. */
void func_01F074CC(Table *t) {
    s32 i;

    for (i = 0; i < 8; i++) {
        t->e[i].obj = 0;
        t->e[i].name = 0;
    }
}
