#include "common.h"


/* Clears flag 0x40 of the entry and sets flag 0x80. */
void func_L00_007751C8(s32 *entry_flags) {
    *entry_flags = (*entry_flags & 0xFFFFFFBF) | 0x80;
}
