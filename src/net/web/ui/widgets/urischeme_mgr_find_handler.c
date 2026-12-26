/* cflags: @ee296 -Os -G0 -fno-strength-reduce -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Entry {
    s32 obj;
    char *name;
} Entry;

typedef struct Table {
    Entry e[8];
} Table;

extern s32 libc_strcmp(char *, char *);

/* Find the object registered under the given name in the 8-entry table. */
s32 urischeme_mgr_find_handler(Table *self, char *name)
{
    s32 i;
    s32 found = 0;

    for (i = 0; i < 8 && found == 0; i++) {
        Entry *e = &self->e[i];

        if (e->obj != 0 && libc_strcmp(self->e[i].name, name) == 0) {
            found = e->obj;
        }
    }
    return found;
}
