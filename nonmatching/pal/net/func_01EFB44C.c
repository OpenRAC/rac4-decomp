/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL near match. BYTES 73/156 (25 words differ).
 *
 * The loop uses different induction registers and delay slots. The halfword next-index decrement also differs.
 * 2/2 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EFB44C nonmatching/pal/net/func_01EFB44C.c --diff
 */
#include "common.h"

typedef struct {
    s16 start;
    s16 stop;
    u16 next;
    u8 pad06[6];
} RangeEntry;

typedef struct {
    u8 pad00[0xBC];
    s32 count;
    u8 padC0[0x58];
    RangeEntry *entries;
} RangeTable;

extern void func_01F0C090(char *, s32);
extern char D_0019D2C0[];

/* Find the range containing the cursor and clamp its next index. */
u16 func_01EFB44C(RangeTable *table, s32 unused, s32 cursor)
{
    s32 i = 0;
    s32 count = table->count;
    s32 offset = 0;
    for (; i < count; i++) {
        RangeEntry *row = (RangeEntry *)((u8 *)table->entries + offset);
        offset += sizeof(*row);
        if (cursor >= row->start && cursor <= row->stop) {
            if (count - 1 < row->next)
                row->next = (u16)table->count - 1;
            return row->next;
        }
    }
    func_01F0C090(D_0019D2C0, 0x742);
    return 0;
}
