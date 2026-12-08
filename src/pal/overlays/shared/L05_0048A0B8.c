/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/effect_0041B550.h"

extern PalEffectQuad D_L05_00222A50;
extern s32 func_L01_005B2560(void *);
extern s32 func_004E1F90(s32, s32, void *);
extern void func_004732B8(u8 *);
extern void func_L05_00488BD0(s32);
extern void func_004FD760(void *obj, s32 flag);

/* Once the vars float at +0x210 drops to zero, spawn the effect and finish the moby. */
s32 func_L05_0048A0B8(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);

    func_L01_005B2560(moby);
    if (*(f32 *)(vars + 0x210) <= 0.0f) {
        func_0041B550(*(PalEffectQuad *)(moby + 0x10),
                      0, 10, 5, 10, 15, 0, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      D_L05_00222A50);
        func_004E1F90(0, 0, moby);
        func_004732B8(moby);
        func_L05_00488BD0((s32)moby);
        func_004FD760(moby, 0);
        return 0;
    }
    return 1;
}
