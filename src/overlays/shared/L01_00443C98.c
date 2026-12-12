#include "common.h"

extern void func_L01_00443848();
extern void func_L01_00443A78();

// Reset the state block of the object's linked data, then run one of two handlers.
void func_L01_00443C98(u8 *arg0) {
    u8 *base = *(u8 **)(arg0 + 0xAC);
    u8 *p = base + 0xE4;
    u8 *other = *(u8 **)(base + 0xE0);

    *(s32 *)(p + 0x1AC) = *(s32 *)(p + 0x348);
    *(s32 *)(p + 0x1BC) = *(s32 *)(p + 0x1B0);
    p[0x559] = 1;
    p[0x575] = 0x53;
    *(s32 *)(p + 0x1A0) = 0;
    *(s32 *)(p + 0x1B0) = 0;
    p[0x574] = 0;
    p[0x576] = 0xFF;
    p[0x577] = 0xFF;
    p[0x578] = 0x7F;
    p[0x579] = 0x7F;
    p[0x57A] = 0x7F;
    p[0x57B] = 0x7F;
    if (*(s32 *)(other + 0x2318) == 1) {
        func_L01_00443848(arg0);
    } else {
        func_L01_00443A78(arg0);
    }
}
