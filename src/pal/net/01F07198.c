/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"

typedef struct Entry {
    s32 obj;
    char *name;
} Entry;

typedef struct Table {
    Entry e[8];
} Table;

extern s32 func_0011A8A0(const char *, const char *);
extern char D_0019E410[];

/* Registers obj under every name of the null-terminated list in the 8-entry table that func_01F07320 searches.
 * Stops with 0 when a name is already registered for obj or when the table is full. */
s32 func_01F07198__pal(Table *self, s32 obj, char **names)
{
    s32 ok = 1;
    s32 k;

    for (k = 0; names[k] != NULL && ok != 0; k++) {
        char *name = names[k];
        Entry *empty = NULL;
        Entry *known = NULL;
        s32 i;

        for (i = 0; i < 8; i++) {
            Entry *e = &self->e[i];

            if (e->obj == 0) {
                empty = e;
            } else if (self->e[i].name != NULL && func_0011A8A0(self->e[i].name, name) == 0 && e->obj == obj) {
                known = e;
            }
        }
        if (known != NULL) {
            func_01F0C090(D_0019E410, 0x6E);
            ok = 0;
        } else if (empty != NULL) {
            empty->name = name;
            empty->obj = obj;
        } else {
            func_01F0C090(D_0019E410, 0x79);
            ok = 0;
        }
    }
    return ok;
}
