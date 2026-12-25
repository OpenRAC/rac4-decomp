#include "common.h"

/* Clears the two fields of the create game screen that make it restore an earlier game (offsets
   0x2A0 and 0x708), so it opens fresh. */
void func_L00_0072EF68(u8 *menu) {
    *(u8 *)(menu + 0x2A0) = 0;
    *(s32 *)(menu + 0x708) = 0;
}
