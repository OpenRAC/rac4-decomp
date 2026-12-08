/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls -fno-gcse */
/*
 * PAL near match. Stock verdict: BYTES 17/224 (14 words differ).
 * Stock positional PAL relocation audit: 4/6 references agree in both carriers.
 * Object-scoped audit with the observed addresses supplied in memory: 6/6 agree.
 * Observed address identities: D_0019E050 -> 0x0019E0D0.
 * The base and walk cursor registers remain swapped.
 * The caller's three-word interface supplies a live table and nonnull key and value pointers.
 * The table count must be between zero and 64. The PAL diagnostic branches alone do not repair
 * an invalid input or table.
 * The observed PAL diagnostic binding is missing from the checked-in table.
 * From the clone root:
 * python tools/check_func.py --version pal func_01F0435C__pal nonmatching/pal/net/func_01F0435C.c --diff
 */
#include "common.h"
#include "network_diagnostic.h"

typedef struct {
    s32 entries[64][2];
    s32 count;
} NetworkCallbackTable;

extern u8 D_0019E050[];
extern s32 func_01F0414C(s32 *, s32);
extern void func_01F041A0(s32 *, char *, char *);

/* Register the given entry unless its key is already present. */
void func_01F0435C__pal(s32 tableAddress, s32 key, s32 value)
{
    NetworkCallbackTable *table = (NetworkCallbackTable *)tableAddress;
    s32 (*entry)[2];
    s32 i;

    if (key == 0 || value == 0)
        func_01F0C090((char *)D_0019E050, 0x5A);
    i = 0;
    if (table->count > 0) {
        entry = table->entries;
        do {
            if (func_01F0414C(*entry++, key) != 0)
                return;
        } while (++i < table->count);
    }
    if (table->count < 64) {
        func_01F041A0(table->entries[table->count], (char *)key, (char *)value);
        table->count++;
    } else {
        func_01F0C090((char *)D_0019E050, 0x75);
    }
}
