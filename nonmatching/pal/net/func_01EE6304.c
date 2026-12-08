/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL near match. SIZE ours 8 / disc 88.
 *
 * The live PAL entry skips the retained two-entry clearing loop and only resets the count. The compiled draft omits the skipped span.
 * The compiled live-path draft has no relocations.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EE6304 nonmatching/pal/net/func_01EE6304.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x3A08];
    s32 count;
} EntryTable;

/* Reset the bank count. The retail entry jumps past the old clearing loop. */
void func_01EE6304(EntryTable *table)
{
    table->count = 0;
}
