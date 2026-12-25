/* cflags: -mno-split-addresses */
#include "common.h"

/* Clears flag 2 of the entry and sets flag 4. */
void func_L00_00775120(s32 *entry_flags) {
    *entry_flags = (*entry_flags & 0xFFFFFFFD) | 4;
}
