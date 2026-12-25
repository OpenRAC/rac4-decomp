#include "common.h"


/* Clears flag 8 of the entry and sets flag 0x10. */
void func_L00_00775190(s32 *entry_flags) {
    *entry_flags = (*entry_flags & 0xFFFFFFF7) | 0x10;
}
