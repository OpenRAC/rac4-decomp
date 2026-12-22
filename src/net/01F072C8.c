/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Entry {
    s32 obj;
    s32 name;
} Entry;

typedef struct Table {
    Entry e[8];
} Table;

/* Clear every entry of the table that refers to the given object. */
void func_01F072C8(Table *self, s32 key) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (self->e[i].obj == key) {
            self->e[i].obj = 0;
            self->e[i].name = 0;
        }
    }
}
