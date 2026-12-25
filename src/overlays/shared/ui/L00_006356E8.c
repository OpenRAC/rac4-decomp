#include "common.h"

extern u8 D_0030EFA0[];

/* Writes 2 to the first word of record `index` in D_0030EFA0 (0x50 bytes each). */
void func_L00_006356E8(s32 index) {
    *((s32 *)(D_0030EFA0 + (index * 0x50))) = 2;
}
