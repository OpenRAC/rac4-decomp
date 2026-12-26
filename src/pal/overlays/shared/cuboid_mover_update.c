/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    s32 out[4];
    s32 from[4];
    s32 to[4];
    s32 f30;
    s32 f34;
    f32 f38;
    f32 f3C;
} Type1;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Type1 *fAC;
} Type2;

typedef struct {
    u8 pad0[0xBC];
    s16 fBC;
    u8 padBE[0x100 - 0xBE];
} Type3;

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x40];
} Type4;

extern void moby_set_always_update(Type2 *);
extern void func_00474368(Type2 *, s32, s32);
extern f32 (**class_vtable_get_pal(s32, s32, s32))(Type3 *);
extern f32 func_00476080(f32 *, f32, f32);
extern Type3 *D_002214F4;
extern Type4 *level_cuboids_l01;

/* Moves up to four places between two others each, as far as the state of the watched object says. */
void cuboid_mover_update(Type2 *self) {
    Type1 *vars = self->fAC;

    switch (self->f20) {
    case 0:
        moby_set_always_update(self);
        func_00474368(self, 1, -1);
        break;
    case 1:
        if (vars->f30 != -1) {
            Type3 *watched = &D_002214F4[vars->f30];
            f32 (**hook)(Type3 *) = class_vtable_get_pal(watched->fBC, 0x14, 8);

            if (hook != NULL && watched != NULL) {
                f32 share = (*hook)(watched);
                s32 i;

                share = share < 1.0f ? share : 1.0f;
                share = share > 0.0f ? share : 0.0f;
                if (vars->f38 <= 0.0f) {
                    vars->f3C = share;
                } else {
                    func_00476080(&vars->f3C, share, 1.0f / (s32)(vars->f38 * 50.0f));
                }
                for (i = 0; i < 4; i++) {
                    if (vars->out[i] != -1 && vars->from[i] != -1 && vars->to[i] != -1) {
                        *(vu0_q *)((u8 *)level_cuboids_l01 + vars->out[i] * sizeof(Type4) + 0x30) = vu0_lerp_xyz(
                            level_cuboids_l01[vars->from[i]].f30, level_cuboids_l01[vars->to[i]].f30, vu0_float_x(share));
                    }
                }
            }
        }
        break;
    }
}
