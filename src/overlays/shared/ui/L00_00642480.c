#include "common.h"

/* Returns the first byte of entry `index` in D_004CA548, a table of 0x14-byte records. */
u8 func_L00_00642480(u32 index) {
    extern u8 D_004CA548[];
    return D_004CA548[index * 0x14];
}
