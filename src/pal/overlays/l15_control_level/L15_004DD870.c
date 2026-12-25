/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0x55 - 0x20];
    u8 f55;
    u8 pad56[0x6A - 0x56];
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

struct Vars {
    u8 pad000[0x108];
    Moby *f108;
    Moby *f10C;
    u8 pad110[0x1CC - 0x110];
    s32 f1CC;
    u8 pad1D0[0x2F0 - 0x1D0];
    vu0_q f2F0;
    u8 pad300[0x302 - 0x300];
    s16 f302;
    u8 pad304[0x32C - 0x304];
    f32 f32C;
};

extern s32 D_002225A0;
extern s32 D_002225D0;

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0044EEA8(void *, Moby *, vu0_q, s32, s32, s32, s32, f32);
extern s32 func_00453CE8(s32 *);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00474148(Moby *, s32, s32, f32);
extern void func_0047BC58(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern vu0_q moby_get_random_surface_point(Moby *, s32);
extern void func_0049B3A8(s32, s32, s32);
extern s32 sound_play_class_at(s32, s32, Moby *, s32, s32);
extern void func_L15_004DF1B8(Moby *, s32, f32);

/* Whether the object enters its state in this frame; marks it as entered. */
static __inline__ s32 enter_state(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Per-frame update of an object with two parts that is breaking down: sparks at one of the three at random times, then one large burst, and it goes three seconds later. */
void func_L15_004DD870(Moby *moby) {
    Vars *vars = moby->fAC;

    if (enter_state(moby)) {
        func_00474148(vars->f108, 0x20, 8, 0.0f);
        vars->f108->f55 |= 0x10;
        func_L15_004DF1B8(moby, 4, 0.0f);
        vars->f1CC = 8;
        moby->f6A = 0;
        vars->f2F0 = 0;
        func_0047BC58(moby, 0xFFFF, vu0_zero_r(), 5.0f, 10.0f, 6.0f, 10.0f, 0xFF, -1.0f, -1.0f, 0xFA, 1, 6, 0x64, 1.0f, 1.0f, 3, 3, 0, 0);
    }
    if (func_00453CE8(&vars->f1CC)) {
        Moby *part = 0;

        switch (func_00472E70(1, 3)) {
        case 1:
            part = moby;
            break;
        case 2:
            part = vars->f108;
            break;
        case 3:
            part = vars->f10C;
            break;
        }
        if (vars->f302 == 0) {
            vu0_q place = vu0_add_xyz(moby_get_random_surface_point(part, -1), vars->f2F0);

            explosion_spawn(place, 0, 0xA, 0xA, 0xA, 0xA, 0xA, 0, func_00472EB8(0.5f, 2.0f), 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&D_002225D0);
        }
        func_0044EEA8(&D_002225A0, part, vu0_zero_r(), 0xFFFF, 0x4F208080, 2, 3, 1.0f);
        vars->f1CC = func_00472E70(2, 8);
    }
    if (vars->f32C != 0.0f) {
        if (moby->f6A == 0) {
            sound_play_class_at(0x23, 0, moby, 0, 0x260B);
            explosion_spawn(moby->f10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 4, 4.0f, 4.0f, 0.0f, 0.0f, 1, 1, 1, 1, 1, 0, 0, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&D_002225D0);
            func_0047BC58(moby, 0xFFFF, vu0_zero_r(), 5.0f, 10.0f, 6.0f, 10.0f, 0xFF, -1.0f, -1.0f, 0xFA, 1, 6, 0x64, 1.0f, 1.0f, 3, 3, 0, 0);
            func_0047BC58(vars->f10C, 0xFFFF, vu0_zero_r(), 5.0f, 10.0f, 6.0f, 10.0f, 0xFF, -1.0f, -1.0f, 0xFA, 1, 6, 0x64, 1.0f, 1.0f, 3, 3, 0, 0);
            func_0047BC58(vars->f108, 0xFFFF, vu0_zero_r(), 5.0f, 10.0f, 6.0f, 10.0f, 0xFF, -1.0f, -1.0f, 0xFA, 1, 6, 0x64, 1.0f, 1.0f, 3, 3, 0, 0);
            func_0049B3A8(0, 0x400, 0);
        }
        moby->f6A++;
        if (moby->f6A > 0x96) {
            moby->fBE |= 4;
        }
    }
}
