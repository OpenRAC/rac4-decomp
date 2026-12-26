#include "common.h"
typedef struct ClassOnlyMoby { u8 pad[0xBC]; s16 o_class; } ClassOnlyMoby;
/* Maps the moby class at 0xBC to a small code: 0x1087 gives 3, 0x1864 gives 1, 0x1096 gives 6,
   anything else 0. */
s32 func_L01_004B0120(ClassOnlyMoby *moby) {
    switch (moby->o_class) {
    case 0x1087: return 3;
    case 0x1864: return 1;
    case 0x1096: return 6;
    default: return 0;
    }
}
