#include "common.h"

extern u8 D_004D68C8[];

/* Returns the address of entry `index` in the table of 56-byte records at D_004D68C8. */
s32 func_L00_00701450(s32 index) {
    return (s32)(D_004D68C8 + 56 * index);
}
