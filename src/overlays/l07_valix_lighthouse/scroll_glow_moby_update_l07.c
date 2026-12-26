#include "common.h"
#include "names/levels.h"
/* Donor: src/overlays/shared/scroll_glow_26b3_update.c at 365f808d. */

extern s32 moby_scroll_glow_queue();
extern u8 D_L07_0039D380[];
extern u8 D_L07_0039D3E0[];
extern u8 D_L07_0039D3F8[];
extern u8 D_L07_0039D410[];

s32 D_L07_00220E34 = (s32)D_L07_0039D380;
s32 D_L07_00220E38 = 0x7F804020;
s32 D_L07_00220E3C = 0x00804020;

/* Initializes this level's object state before calling the shared update. */
void scroll_glow_moby_update_l07(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0xAC);

    if (arg0[0x20] == 0) {
        arg0[0x20] = 1;
        *(u8 **)(p + 0x14) = D_L07_0039D3E0;
        *(u8 **)(p + 0x10) = D_L07_0039D3F8;
        *(s32 *)(p + 0xC) = 0;
        *(s32 *)(p + 0x4) = D_L07_00220E34;
        *(s32 *)(p + 0x18) = D_L07_00220E38;
        *(s32 *)(p + 0x1C) = D_L07_00220E3C;
        *(u8 **)(p + 0x8) = D_L07_0039D410;
        *(s32 *)(p + 0x0) = 0;
        *(s32 *)(p + 0x20) = D_L07_00220E38;
    }
    moby_scroll_glow_queue(arg0);
}
