/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    f32 f20;
    s32 f24;
    u8 pad28[0xC];
    s32 f34;
} Vars;
typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x48];
    u8 f69;
    u8 pad6A[0x42];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Moby;
typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;

extern Sound *sound_from_handle(s16);
extern void func_00474368(Moby *, s32, s32);
extern void func_004E0E88(s32 *, Moby *, s32);
extern void sound_stop_handle(s32);
extern s32 func_L07_0049B880(Moby *);
extern s32 func_L07_0049BA20(Moby *);

/* Four lanes from two pairs. */
static __inline__ vu0_q four(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Stops the moby's own sound if it still plays. */
static __inline__ void stop_sound(Moby *moby, s32 *handle) {
    Sound *sound = sound_from_handle(*handle);

    if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
        sound_stop_handle(*handle);
        *handle = -1;
    }
}

/* A sliding door: moves between its two places in three seconds, with a sound, and changes direction when somebody comes or goes. */
void func_L07_0049B620(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q start;
    vu0_q way;
    f32 rate;

    if (vars == 0) {
        return;
    }
    if (moby->f20 == 0) {
        func_L07_0049B880(moby);
        return;
    }
    way = four(vu0_xy_const(0x408CCCCD, 0), vu0_z_const(0));
    vars->f10 = vu0_add_xyz(vars->f0, vu0_turn_xyz(way, moby->fC0));
    rate = 0.0066666673f;
    switch (moby->f20) {
    case 1:
        vars->f20 -= rate;
        if (vars->f20 <= 0.0f) {
            vars->f20 = 0.0f;
            stop_sound(moby, &vars->f34);
        } else {
            func_004E0E88(&vars->f34, moby, 0);
        }
        start = vars->f0;
        moby->f10 = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(vars->f10, start), vu0_load_x(vars->f20)), start);
        if (moby->f69 != 1 && func_L07_0049BA20(moby) != 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        vars->f20 += rate;
        if (vars->f20 >= 1.0f) {
            vars->f20 = 1.0f;
            stop_sound(moby, &vars->f34);
        } else {
            func_004E0E88(&vars->f34, moby, 0);
        }
        start = vars->f0;
        moby->f10 = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(vars->f10, start), vu0_load_x(vars->f20)), start);
        if (moby->f69 == 1) {
            func_00474368(moby, 1, -1);
        } else if (vars->f24 == 0 && func_L07_0049BA20(moby) == 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
}
