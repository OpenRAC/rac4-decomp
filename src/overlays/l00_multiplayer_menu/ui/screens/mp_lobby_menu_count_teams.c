#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern u8 *match_setup;

/* Counts distinct values among the active entries' 0xFA-table bytes. */
s32 mp_lobby_menu_count_teams(void) {
    u8 seen[10];
    s32 count;
    s32 i;
    u8 *p;
    u8 *tbl;

    count = 0;
    libc_memset(seen, 0, 10);
    tbl = match_setup + 0xFA;
    p = match_setup;
    for (i = 0; i < 10; i++, p += 0x10) {
        if (*p == 0) {
            continue;
        }
        if (seen[tbl[i]] != 0) {
            continue;
        }
        seen[tbl[i]] = 1;
        count++;
    }
    return count;
}
