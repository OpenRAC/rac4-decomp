#include "common.h"


/* Clears flag 0x400 of the entry. */
void func_L00_00775178(s32 *entry_flags) {
    *entry_flags &= 0xFFFFFBFF;
}
