#include "common.h"


/* Clears flag 0x200 of the entry and sets flag 0x400. */
void func_L00_00775158(s32 *entry_flags) {
    *entry_flags = (*entry_flags & 0xFFFFFDFF) | 0x400;
}
