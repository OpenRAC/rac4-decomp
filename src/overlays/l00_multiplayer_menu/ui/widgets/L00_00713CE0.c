#include "common.h"

/* Stores the number of visible rows. */
void func_L00_00713CE0(u8 *list, s32 rows) {
    *(s32 *)(list + 0x10E70) = rows;
}
