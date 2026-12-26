/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Entry {
    s32 obj;
    char *name;
} Entry;

typedef struct Table {
    Entry e[8];
} Table;

extern s32 libc_strcmp(const char *, const char *);
extern char str_urischeme_mgr_cpp[];

/* Registers obj under every name of the null-terminated list in the 8-entry table that `urischeme_mgr_find_handler` searches.
 * Stops with 0 when a name is already registered for obj or when the table is full. */
s32 urischeme_mgr_add_names(Table *self, s32 obj, char **names)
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
            } else if (self->e[i].name != NULL && libc_strcmp(self->e[i].name, name) == 0 && e->obj == obj) {
                known = e;
            }
        }
        if (known != NULL) {
            assert_fail(str_urischeme_mgr_cpp, 0x6E);
            ok = 0;
        } else if (empty != NULL) {
            empty->name = name;
            empty->obj = obj;
        } else {
            assert_fail(str_urischeme_mgr_cpp, 0x79);
            ok = 0;
        }
    }
    return ok;
}
