#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

extern Target hit_records[];

extern void func_L00_0061E5D0(u8 *, s32, s32);
extern s32 func_00483D08(u8 *);
extern s32 color_pulse_step(u8 *, s32, s32, f32);
extern s32 func_00472E70(s32, s32);
extern u8 *moby_damage_get(u8 *, s32, s32);
extern void func_00481900(u8 *, s32, void *, s32, s32, s32, f32);
extern void func_L01_00457FE0(void);

s32 func_L01_00457CC0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *hit;
    u8 c;
    s32 n;

    func_L00_0061E5D0(moby, 5, -1);
    if (func_00483D08(moby) != 1 && moby[0x20] != 4) {
        if (moby[0x23] < 0x78) {
            moby[0x23] = moby[0x23] + 5.0f;
        } else {
            n = color_pulse_step(vars + 0x2A0, 0x78, 0xAA, 0.12566371f) + func_00472E70(-9, 9);
            moby[0x23] = n;
            c = moby[0x23] > 0xAA ? 0xAA : moby[0x23];
            moby[0x23] = c < 0x78 ? 0x78 : c;
        }
    } else if (moby[0x23] >= 7) {
        moby[0x23] = moby[0x23] - 5.0f;
    } else {
        moby[0x23] = 0;
    }
    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = moby_damage_get(moby, 0x800, 0);
    }
    if (hit != NULL && *(s32 *)(vars + 0x29C) != 0 && func_00483D08(moby) == 0 && moby[0x20] != 4 &&
        (*(u16 *)(moby + 0x34) & 0x4000)) {
        func_00481900(moby, 1, func_L01_00457FE0, 1, 0, 0, 0.0f);
    }
    moby[0x2C] = 0xFF;
    return 1;
}
