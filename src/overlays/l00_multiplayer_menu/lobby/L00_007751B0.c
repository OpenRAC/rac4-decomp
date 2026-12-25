#include "common.h"


/* Clears flag 0x10 of the entry. */
void func_L00_007751B0(s32 *entry_flags) {
    *entry_flags &= 0xFFFFFFEF;
}
