/* Not matching yet: SIZE ours 300 / disc 304 (tools/try_func.py func_01F07198 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    s32 value;
    char *name;
} Binding;

extern s32 func_0011A8A0(char *, char *);
extern void func_01F0C090(const char *, s32);
extern char D_0019E390[];

/* Adds each name of the list to the table of eight bindings with the given value. */
s32 func_01F07198(Binding *table, s32 value, char **names)
{
    s32 ok = 1;

    if (*names != 0) do {
        char *name = *names;
        Binding *empty = 0;
        Binding *same = 0;
        s32 i;

        for (i = 0; i < 8; i++) {
            Binding *entry = &table[i];

            if (entry->value == 0)
                empty = entry;
            else if (table[i].name != 0 && func_0011A8A0(table[i].name, name) == 0) {
                if (entry->value == value)
                    same = entry;
            }
        }
        if (same != 0) {
            func_01F0C090(D_0019E390, 0x6E);
            ok = 0;
        } else if (empty != 0) {
            empty->name = name;
            empty->value = value;
        } else {
            func_01F0C090(D_0019E390, 0x79);
            ok = 0;
        }
        names++;
    } while (*names != 0 && ok);
    return ok;
}
