/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef int PalEffectQuad __attribute__((mode(TI)));

extern void func_L06_00408D38(u8 *);
extern s32 func_004E1F90(s32, s32, void *);
extern void func_004E1A58(void *, s32);
extern s32 func_0041B500(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                      f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                      s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                      PalEffectQuad);
extern void func_0046BDD0(u8 *);
extern void func_00473A88(u8 *, s32, s32);
extern PalEffectQuad D_00222450;

static __inline__ u8 differs(f32 a, f32 b) {
    if (a == b) return 0; return 1;
}

/* Keeps the parent moby at this one's position while it matches, and bursts it when flagged. */
void func_L06_00408B38(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (moby[0x20] == 0) {
        func_L06_00408D38(moby);
    }
    if (moby[0x20] == 1) {
        if (differs(*(f32 *)(*(u8 **)(vars + 0x60) + 0x18), *(f32 *)(moby + 0x18))) {
            if (*(s16 *)(moby + 0x6E) == -1) {
                *(s16 *)(moby + 0x6E) = func_004E1F90(1, 4, moby);
            }
        } else {
            *(s16 *)(moby + 0x6E) = -1;
            func_004E1A58(moby, 1);
        }
        *(PalEffectQuad *)(*(u8 **)(vars + 0x60) + 0x10) = *(PalEffectQuad *)(moby + 0x10);
        if (moby[0xBE] & 4) {
            func_0041B500(vu0_add_z(*(vu0_q *)(moby + 0x10), vu0_const_x(0x3F800000)),
                          0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222450);
            func_0046BDD0(*(u8 **)(vars + 0x60));
            *(s32 *)(vars + 0x60) = 0;
            *(s16 *)(moby + 0x6E) = -1;
            func_004E1A58(moby, 1);
            func_004E1F90(0, 0, moby);
            func_00473A88(moby, 2, -1);
        }
    }
}
