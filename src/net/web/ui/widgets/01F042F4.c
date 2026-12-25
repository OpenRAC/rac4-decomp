/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

extern void libc_memset(void *, s32, s32);
extern void func_01F040A4(s32 *);
/* Clears all 64 pairs and the count at +0x200. */
void func_01F042F4(s32 *table)
{
    s32 *slot = table;
    s32 i = 0x3F;
    for (; i != -1; i--) {
        func_01F040A4(slot);
        slot += 2;
    }
    libc_memset(table, 0, 0x200);
    *(s32 *)((char *)table + 0x200) = 0;
}
