#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void snd_cd_read_sync(s32 arg0, s32 arg1, s32 arg2);
extern u8 disc_file_table_short[];

// Calls `snd_cd_read_sync` on `disc_file_table_short`, then copies a word from 0x1E0 bytes back into each of 21 records starting at `disc_file_table_short` + 0xC620.
void disc_toc_load(void) {
    u8 *base;
    u8 *p;
    s32 n;

    base = disc_file_table_short;
    snd_cd_read_sync(0x3E9, 0x1A, (s32)base);
    n = 0x14;
    p = base + 0xC620;
    do {
        n -= 1;
        *(s32 *)p = *(s32 *)(p - 0x1E0);
        p += 0x18;
    } while (n >= 0);
}
