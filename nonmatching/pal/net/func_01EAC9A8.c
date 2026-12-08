/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 25/164 (7 words differ).
 *
 * The allocation-status branch changes when the count is loaded and shifts the failure exit and initialization setup.
 * 2/2 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EAC9A8 nonmatching/pal/net/func_01EAC9A8.c --diff
 */
#include "common.h"

typedef struct {
    s16 kind;
    u8 pad02[2];
} NetIndex;

typedef struct {
    u8 pad00[4];
    u32 count;
    s32 entries;
} NetIndexTable;

extern s32 func_01EA95C0(s32 *memory);
extern s32 func_01EA9550(s32 *memory, s64 size);

/* Replaces the index array and initializes each entry to the unused marker. */
s32 func_01EAC9A8(u32 requested, NetIndexTable *table)
{
    s32 result = 0xDAC2;

    if (table != NULL) {
        s32 *memory = &table->entries;
        table->count = ((requested >> 4) << 4) + 16;
        func_01EA95C0(memory);
        if (func_01EA9550(memory, (u32)(table->count * sizeof(NetIndex))) != 0) {
            return 0xDAC4;
        }
        if (table->count != 0) {
            u32 i = 0;
            NetIndex *entries = (NetIndex *)*memory;
            do {
                i++;
                entries->kind = -1;
                entries++;
            } while (i < table->count);
        }
        result = 0;
    }
    return result;
}
