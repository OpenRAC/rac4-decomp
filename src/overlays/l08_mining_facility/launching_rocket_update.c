/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x10];
    union { vu0_q q; f32 f[4]; } position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x31 - 0x24];
    u8 f31;
    u8 pad32[0xAC - 0x32];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xE0 - 0xBF];
    vu0_q fE0;
} Moby;

typedef struct {
    u8 pad00[4];
    Moby *f4;
    u8 pad08[0x50 - 8];
} Part;

typedef struct {
    vu0_q f0[4];
    Part f40[5];
    s32 f1D0;
    u8 pad1D4[0x1E0 - 0x1D4];
} Group;

struct Vars {
    u8 pad000[0xC];
    f32 speed;
    f32 f10;
    f32 f14;
    u8 pad018[0x20 - 0x18];
    Group f20[3];
    Moby *f5C0[8];
};

extern void moby_delete(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_L00_005EE7E8(Moby *, f32 *, f32 *, f32, f32, f32);
extern s32 func_L01_00626740(s32, Moby *);
extern s32 func_L08_004D03F0(Moby *);
extern void func_L08_004D04F0(Moby *);
extern void func_L08_004D05C8(Moby *);
extern void func_L08_004D0FA8(Moby *);

/* Takes one step off the alpha of every part. */
static __inline__ void fade_parts(Vars *vars) {
    s32 group, i;

    for (group = 0; group < 3; group++) {
        for (i = 0; i < vars->f20[group].f1D0; i++) {
            if (vars->f20[group].f40[i].f4 != 0) {
                vars->f20[group].f40[i].f4->alpha--;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (vars->f5C0[i] != 0) {
            vars->f5C0[i]->alpha--;
        }
    }
}

/* Removes every part. */
static __inline__ void remove_parts(Vars *vars) {
    s32 group, i;

    for (group = 0; group < 3; group++) {
        for (i = 0; i < vars->f20[group].f1D0; i++) {
            if (vars->f20[group].f40[i].f4 != 0) {
                moby_delete(vars->f20[group].f40[i].f4);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (vars->f5C0[i] != 0) {
            moby_delete(vars->f5C0[i]);
        }
    }
}

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 enter_state(Moby *moby) {
    s32 fresh = (moby->fBE ^ 1) & 1;

    if (fresh != 0) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Returns the smaller of a and b. */
static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

/* Flies a rocket by its state: waiting, climbing faster and faster, fading out with all its parts, gone.
 * The do { } while (0) round the last call gives the disc's saved registers (s2 and s3). */
void launching_rocket_update(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q step;

    if (func_L08_004D03F0(moby)) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (!func_L01_00626740(0, moby)) {
            sound_play_moby(0, 4, moby);
        }
        if (!func_L01_00626740(1, moby)) {
            sound_play_moby(1, 4, moby);
        }
        if (moby->f31 != 0) {
            func_L00_005EE7E8(moby, &vars->f10, &vars->f14, 0.25f, 0.043633234f, -1.0f);
        }
        func_L08_004D0FA8(moby);
        if (moby->f31 != 0) {
            func_L08_004D04F0(moby);
        }
        break;
    case 2:
        if (enter_state(moby)) {
            sound_stop_by_index(0, moby);
            sound_stop_by_index(1, moby);
            vars->speed = 0.0f;
        }
        if (!func_L01_00626740(2, moby)) {
            sound_play_moby(2, 4, moby);
        }
        func_L00_005EE7E8(moby, &vars->f10, &vars->f14, 0.25f, 0.043633234f, -1.0f);
        vars->speed = smaller(0.050000004f, vars->speed + 0.0033333334f);
        step = vu0_resize_copy(moby->fE0, vars->speed);
        moby->position.q = vu0_add_xyz(moby->position.q, step);
        func_L08_004D0FA8(moby);
        func_L08_004D04F0(moby);
        if (vu0_load_f(&moby->position.f[2]) > 475.0f) {
            moby->alpha--;
            fade_parts(vars);
            if (moby->alpha == 0) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        sound_stop_by_index(2, moby);
        remove_parts(vars);
        moby_delete(moby);
        return;
    }
    do {
        func_L08_004D05C8(moby);
    } while (0);
}
