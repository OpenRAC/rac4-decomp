#include "common.h"


/* Clears flag 0x80 of the entry. */
void func_L00_007751E8(s32 *entry_flags) {
    *entry_flags &= 0xFFFFFF7F;
}
