#include "common.h"


/* Clears flag 4 of the entry. */
void func_L00_00775140(s32 *entry_flags) {
    *entry_flags &= 0xFFFFFFFB;
}
