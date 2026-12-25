/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    f32 fC;
    f32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[0xC];
    u8 f30[0x50];
    u8 f80[0x50];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31[0x7B];
    Vars *fAC;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x41];
} Moby;

extern Moby *moby_array;
extern s32 D_00222D60;
extern s16 *moby_group_lists[];

extern void moby_set_state(Moby *, s32, s32);
extern void func_L00_0061E5D0(Moby *, s32, s32);
extern s32 func_L01_00569478(void *, void *);
extern s32 func_L01_0056DB18(s32);

/* Updates a marker: waits until it is asked for, then sits at a moby, in the middle of a group or at a place,
   and shows its sign until its time is over. */
void func_L01_00492948(Moby *moby) {
    Vars *vars = moby->fAC;

    switch (moby->f20) {
    case 0:
        moby->f30 = 0xFF;
        if (vars->f0 < 0) {
            vars->f0 = 0x11;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->f1C != -1 && !func_L01_0056DB18(vars->f1C)) {
            break;
        }
        if (vars->f14 == 0 || (vars->f14 == 1 && (moby->fBE & 4)) || (vars->f14 == 2 && func_L01_00569478(vars->f30, 0))) {
            moby->fBE &= 0xFB;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (vars->f4 != -1) {
            moby->f10 = moby_array[vars->f4].f10;
        } else if (vars->f8 != -1) {
            s32 count = 0;
            vu0_q middle = 0;
            s16 *id;

            for (id = moby_group_lists[vars->f8]; (vars->f8 & 0xFF) != 0xFF && vars->f8 <= D_00222D60 && id != 0
                 && (id[-1] >= 0 || id == moby_group_lists[vars->f8]); id++) {
                Moby *member = &moby_array[*id & 0x7FFF];

                if (member == 0) {
                    break;
                }
                middle = vu0_add_xyz(middle, member->f10);
                count++;
            }
            if (count > 0) {
                moby->f10 = vu0_scale_xyz(middle, vu0_float_x(1.0f / count));
            }
        } else if (vars->fC >= 0.0f && vars->f10 >= 0.0f) {
            moby->f10 = vu0_set_xy(moby->f10, vu0_join(vu0_quad_floats(vars->fC, vars->f10), vu0_pair_const_q(0, 0)));
        }
        func_L00_0061E5D0(moby, vars->f0, -1);
        if (vars->f20 != -1 && !func_L01_0056DB18(vars->f20)) {
            break;
        }
        if ((vars->f18 == 1 && (moby->fBE & 4)) || (vars->f18 == 2 && func_L01_00569478(vars->f80, 0))) {
            moby->fBE &= 0xFB;
            moby_set_state(moby, 3, -1);
        }
        break;
    }
}
