#include "common.h"
#include "names/pal/levels.h"

extern s32 moby_2125_spawn_copy(u8 *);
extern s32 func_00484A60(u8 *);
extern s32 moby_motion_attach_partner(u8 *, s32, s32, f32);
extern void moby_reaction_vars_setup(u8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void flying_rider_destroy(u8 *);

/* Fills the moby blocks at +0x50, +0x280, +0x310 and +0x3B0, then runs `flying_rider_destroy`. */
void flying_rider_init(u8 *moby) {
    u8 *vars;
    u8 *at50;
    u8 *at310;
    u8 *at280;
    u8 *at3B0;
    u8 *bytep;
    s32 have;
    s32 i;

    vars = *(u8 **)(moby + 0xAC);
    *(s32 *)(vars + 0x450) = moby_2125_spawn_copy(moby);
    func_00484A60(moby);
    at50 = vars + 0x50;
    moby_motion_attach_partner(moby, *(s32 *)(vars + 0x450), 0, 3.1415927f);
    moby_reaction_vars_setup(moby, 6, 4, 2, -1, 0xFFFF, 0xFFFF, -1, -1);
    *(f32 *)(at50 + 0x78) = 1.0f;
    at310 = vars + 0x310;
    *(s16 *)(at310 + 0x1C) = 3;
    *(f32 *)(at310 + 0x34) = 128.0f;
    *(s16 *)(at310 + 0x1A) = 1;
    at280 = vars + 0x280;
    have = *(s32 *)(at280 + 4);
    *(s16 *)(at280 + 0x2C) = 8;
    at280[0x30] = 0x28;
    at280[0x32] = 0x40;
    *(f32 *)(at280 + 0x14) = 2.0f;
    at280[0x3C] = 1;
    *(s32 *)(at280 + 0x78) = -0x101;
    at280[0x36] = 0;
    if (have == 0) {
        *(s32 *)(at280 + 4) = 0x14;
        *(f32 *)(vars + 0x280) = (f32)*(s32 *)(vars + 0x284);
    }
    bytep = vars + 0x288;
    at3B0 = vars + 0x3B0;
    for (i = 0; i < 1; i++) {
        if (bytep[i] == 0) {
            bytep[i] = 1;
        }
    }
    *(f32 *)(at3B0 + 4) = 1.0f;
    *(s32 *)(at3B0 + 8) |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    flying_rider_destroy(moby);
}
