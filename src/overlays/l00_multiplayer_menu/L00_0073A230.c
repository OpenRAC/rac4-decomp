#include "common.h"

extern u8 *D_0021DFE8;
extern s32 D_172160[];

s32 func_L00_0073A230(void *arg0, s32 id)
{
    u8 *p = D_0021DFE8;
    s32 *ids;
    u8 *used;
    s32 i;
    if (p != 0) {
        i = 0;
        used = p + 0x104;
        ids = (s32 *)(p + 0x174);
        for (; i < 10; i++, ids++) {
            if (used[i] != 0xFF) {
                if (*ids == id || D_172160[13] == id)
                    return 1;
            }
        }
    }
    return 0;
}
