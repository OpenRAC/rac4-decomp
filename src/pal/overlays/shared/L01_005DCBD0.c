#include "common.h"

typedef struct {
    u8 pad00[8];
    s32 f8;
    u8 pad0C[0x54 - 0xC];
} Entry;

extern Entry D_002F32B8[];

/* Read the flags of one of the four records. */
s32 func_L01_005DCBD0(u32 index)
{
    switch (index) {
        case 0:
        case 1:
        case 2:
        case 3:
            return D_002F32B8[index].f8;
        default:
            return 0;
    }
}
