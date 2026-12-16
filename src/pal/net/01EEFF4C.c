/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_string.h"
#include "network_diagnostic.h"
#include "core_string.h"

typedef struct { char bytes[127]; } Pair;
typedef struct { Pair entries[16]; } Table;

extern char D_0019C580__pal[];
extern void *func_0011A518(void *, s32, u32);

/* Replace or remove a value, remembering the first available slot for insertion. */
s32 func_01EEFF4C__pal(Table *table, char *key, char *value)
{
    u32 length;
    u32 i;
    char *freeSlot;
    if (table->entries[15].bytes[126])
        func_01F0C090(D_0019C580__pal, 0x4C);
    length = func_0011AB04(key);
    if (length + func_0011AB04(value) + 2 >= 128) {
        func_01F0C090(D_0019C580__pal, 0x55);
        return 0;
    }
    freeSlot = NULL;
    for (i = 0; i < 16; ++i) {
        char *slot = table->entries[i].bytes;
        if (slot[126])
            func_01F0C090(D_0019C580__pal, 0x60);
        if (!slot[0] && !freeSlot) {
            freeSlot = slot;
        } else if (func_0011A8A0(slot, key) == 0) {
            if (!value[0]) {
                func_0011A518(slot, 0, 127);
            } else {
                char *text = slot + length + 1;
                u32 size = 126 - length;
                func_0011A518(text, 0, size);
                func_01EEDCD0(text, value, size);
            }
            return 1;
        }
    }
    if (freeSlot) {
        func_01EEDCD0(freeSlot, key, 127);
        func_01EEDCD0(freeSlot + length + 1, value, 126 - length);
        return 1;
    }
    func_01F0C090(D_0019C580__pal, 0x88);
    return 0;
}
