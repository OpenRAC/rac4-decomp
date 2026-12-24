/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q offset;
    vu0_q tip;
    f32 scale;
    s32 place;
    s32 sound;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[2];
    vu0_q axes[3];
    u8 padF0[0x10];
} Moby;

typedef struct {
    void (*f0)(Moby *);
    void (*f4)(Moby *);
    s32 (*f8)(Moby *);
} Hook;

typedef struct {
    u8 pad00[0x10];
    u8 active;
    u8 pad11[0xB];
    Moby *owner;
} Sound;

extern Moby *D_00222614;

extern Sound *func_00453EB0(s16);
extern Hook *func_0046D428(s32, s32, s32);
extern void func_00473A88(Moby *, s32, s32);
extern void func_004E1AE8(s32);
extern s32 func_L07_0049A2A8(Moby *);
extern void func_L07_0049A3A0(void *);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ s32 plays(Moby *moby, s16 handle) {
    s32 on = 0;
    Sound *sound = func_00453EB0(handle);

    if (sound != NULL && moby == sound->owner) {
        on = sound->active != 0;
    }
    return on;
}

static __inline__ void silence(Moby *moby, Vars *vars) {
    if (plays(moby, vars->sound)) {
        func_004E1AE8(vars->sound);
        vars->sound = -1;
    }
}

/* Runs an object that swings out from its place and back: out, in, two states at rest, and a wait until the place lets it go. */
void func_L07_00499F78(Moby *moby) {
    Vars *vars = moby->vars;
    Hook *hook;
    s32 free;
    f32 rate;

    if (vars == NULL) {
        return;
    }
    if (moby->state == 0) {
        func_L07_0049A2A8(moby);
        return;
    }
    vars->tip = vu0_add_xyz(vars->offset, vu0_turn_xyz(join(vu0_xy_const(0x408CCCCD, 0), vu0_z_const(0)), moby->axes));
    rate = 0.00416666688f;
    switch (moby->state) {
    case 1:
        vars->scale += rate;
        if (vars->scale >= 1.0f) {
            vars->scale = 1.0f;
            func_00473A88(moby, 3, -1);
        }
        func_L07_0049A3A0(moby);
        if (vars->place >= 0) {
            vu0_q size = vu0_load_x(vars->scale);

            moby->position = vu0_add_xyz(vu0_scale_xyz(vars->offset, size), D_00222614[vars->place].position);
        }
        break;
    case 2:
        func_L07_0049A3A0(moby);
        vars->scale -= rate;
        if (vars->scale <= 0.0f) {
            vars->scale = 0.0f;
            func_00473A88(moby, 4, -1);
            if (vars->place >= 0) {
                hook = func_0046D428(D_00222614[vars->place].class_id, 0x13, 0xC);
                if (hook != NULL) {
                    hook->f0(&D_00222614[vars->place]);
                }
            }
        }
        if (vars->place >= 0) {
            vu0_q size = vu0_load_x(vars->scale);

            moby->position = vu0_add_xyz(vu0_scale_xyz(vars->offset, size), D_00222614[vars->place].position);
        }
        break;
    case 3:
        silence(moby, vars);
        if (vars->place >= 0) {
            moby->position = vu0_add_xyz(vars->offset, D_00222614[vars->place].position);
        }
        break;
    case 4:
        silence(moby, vars);
        if (vars->place >= 0) {
            moby->position = D_00222614[vars->place].position;
        }
        break;
    case 5:
        free = 1;
        if (vars->place >= 0) {
            hook = func_0046D428(D_00222614[vars->place].class_id, 0x13, 0xC);
            if (hook != NULL) {
                free = hook->f8(&D_00222614[vars->place]);
            }
        }
        if (free) {
            func_00473A88(moby, 1, -1);
        }
        break;
    }
}
