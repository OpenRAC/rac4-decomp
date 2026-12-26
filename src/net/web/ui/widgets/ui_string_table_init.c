/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern void ui_string_pair_clear(s32 *);
/* Clears all 64 pairs and the count at +0x200. */
void ui_string_table_init(s32 *table)
{
    s32 *slot = table;
    s32 i = 0x3F;
    for (; i != -1; i--) {
        ui_string_pair_clear(slot);
        slot += 2;
    }
    libc_memset(table, 0, 0x200);
    *(s32 *)((char *)table + 0x200) = 0;
}
