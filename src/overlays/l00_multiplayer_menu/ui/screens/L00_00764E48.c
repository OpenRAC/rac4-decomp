#include "common.h"

extern u8 D_004EE6B8[];

/* Returns the address of the 16-byte entry at index in the table D_004EE6B8. */
s32 func_L00_00764E48(s32 index) {
    return (s32)(D_004EE6B8 + 16 * index);
}
