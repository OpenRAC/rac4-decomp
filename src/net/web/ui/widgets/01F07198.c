/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-strength-reduce -fno-cse-follow-jumps -fno-cse-skip-blocks */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 value;
    char *name;
} Binding;

extern s32 libc_strcmp(char *, char *);
extern void assert_fail(const char *, s32);
extern char D_0019E390[];

/* Adds each name of the list to the table of eight bindings with the given value. Reports a name that is already bound to the
 * value (line 0x6E) or a full table (line 0x79) and stops there. Returns 0 then, else 1. */
s32 func_01F07198(Binding *table, s32 value, char **names) {
    s32 ok = 1;
    char **cursor;

    if (*names != 0) {
        cursor = names;
        do {
            char *name = *cursor;
            Binding *empty = 0;
            Binding *same = 0;
            s32 i;

            for (i = 0; i < 8; i++) {
                Binding *entry = &table[i];

                if (entry->value == 0) {
                    empty = entry;
                } else {
                    Binding *bound = &table[i];

                    if (bound->name != 0 && libc_strcmp(bound->name, name) == 0 && entry->value == value) {
                        same = entry;
                    }
                }
            }
            if (same != 0) {
                assert_fail(D_0019E390, 0x6E);
                ok = 0;
            } else if (empty != 0) {
                empty->name = name;
                empty->value = value;
            } else {
                assert_fail(D_0019E390, 0x79);
                ok = 0;
            }
            cursor++;
        } while (*cursor != 0 && ok);
    }
    return ok;
}
