/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Vars *fAC;
} Object;

extern s32 func_00453CE8(s32 *);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_0047C6F8(vu0_q, f32, f32 *);
extern u8 *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/*
 * Smoke of a chimney that is in view: now and then a burst of ten fast puffs, and a slow puff every ten frames.
 * ways[0] is unused, as on the disc: its frame has 16 bytes at sp+0 that no instruction reads or writes, below the
 * spark's velocity (ways[1], sp+0x10) and the puff's (ways[2], sp+0x20).
 */
void func_L08_003CA790(Object *self) {
    Vars *vars;
    vu0_q ways[3];
    u8 *puff;
    s32 kind;
    s32 i;

    if (func_0047C6F8(vu0_set_w(self->f10, vu0_w_const(0x3F00)), 100000.0f, NULL) == -1) {
        return;
    }
    vars = self->fAC;
    ways[2] = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3D4CCCCD, 0));
    if (func_00453CE8(&vars->f4) == 0) {
        return;
    }
    kind = 6;
    if (vars->f2 != 0 && func_00472E70(0, 10) == 0) {
        kind = 5;
    }
    if (func_00472E70(0, 40) == 0) {
        u8 *spark;

        for (i = 0; i < 10; i++) {
            vu0_q factor = vu0_float_x(func_00472E70(1, 5));

            ways[1] = vu0_scale_xyz(ways[2], factor);
            spark = func_00495C00(&self->f10, &ways[1], (func_00472EB8(40.0f, 100.0f) * 5.0f + 2.0f) / 6.0f, 3, 0x60204080, 0x00204080, 1000000.0f,
                                 1000000.0f, -10.0f, 7);
            if (spark != NULL) {
                spark[3] = 0x48;
                spark[9] = 0xF2;
            }
        }
    }
    puff = func_00495C00(&self->f10, &ways[2], (func_00472EB8(80.0f, 200.0f) * 5.0f + 2.0f) / 6.0f, 3, 0x50102020, 0x00303030, 500000.0f, 3000000.0f,
                         -10.0f, kind);
    if (puff != NULL) {
        puff[3] = 0x44;
        puff[9] = 0xF2;
        vars->f4 = 10;
    }
}
