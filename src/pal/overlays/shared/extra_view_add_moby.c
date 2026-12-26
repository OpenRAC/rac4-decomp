#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x20];
    s32 mobys[8];
    u8 flags[8];
} ExtraViewList;

extern ExtraViewList D_L01_003B6800;

/* Store a value in the first free slot and return its index. */
s32 extra_view_add_moby(s32 value, s32 flag)
{
    s32 i = 0;

    flag ^= 1;
    do {
        if (D_L01_003B6800.mobys[i] != 0) {
            ++i;
        } else {
            D_L01_003B6800.mobys[i] = value;
            D_L01_003B6800.flags[i] = flag;
            return i;
        }
    } while (i < 8);
    return -1;
}
