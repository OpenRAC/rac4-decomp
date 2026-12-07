#include "common.h"

u8 D_00222880__pal[8] = { 0 };
u8 D_00222890[8] = { 0 };
extern u8 D_003AC378[];

/* Returns the buffer for this id (0, 0x13 or 0x14) and stores its length in *len; 0 for any other id. */
u8 *func_L01_00518118(s32 unused, s32 id, s32 *len)
{
    switch (id) {
    case 0:
        *len = 0x14;
        return D_003AC378;
    case 0x13:
        *len = 0xC;
        return D_00222880__pal;
    case 0x14:
        *len = 8;
        return D_00222890;
    }
    return 0;
}
