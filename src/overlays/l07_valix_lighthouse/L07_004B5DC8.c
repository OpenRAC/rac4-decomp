/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    u8 pad0[0x50];
    u8 motion[0x3C];
    s32 f8C;
    vu0_q start_pos;
    vu0_q start_rot;
    s32 cuboid;
    f32 frames;
    f32 progress;
    s16 fBC;
    u8 at_end;
    u8 one_way;
    s8 anim_start;
    s8 anim_leave_start;
    s8 anim_end;
    s8 anim_leave_end;
    u8 triggered;
    u8 rider;
    u8 sound;
    u8 looped;
    s32 handle;
    s32 padCC;
    f32 fD0;
    f32 fD4;
    f32 fD8;
    f32 fDC;
    f32 last_z;
    s32 timer;
} Vars;

typedef struct {
    vu0_q f0;
    vu0_q pos;
    u8 state;
    u8 pad21[0x13];
    u16 flags;
    u8 pad36[0x12];
    s32 f48;
    u8 pad4C[8];
    u8 anim;
    u8 f55;
    u8 pad56[0xA];
    s32 color;
    u8 pad64[0x48];
    Vars *vars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x31];
    vu0_q rot;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x23C];
    Moby *ground;
    s32 ground_frames;
    u8 pad2F4[0xA];
    s16 f2FE;
} Hero;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x30];
    vu0_q rot;
} Cuboid;

typedef struct {
    u8 pad0[0x10];
    u8 active;
    u8 pad11[0xB];
    Moby *owner;
} Sound;

extern Hero *D_0021E678;
extern s32 D_00222398;
extern Cuboid *D_002226A0;

extern void func_004493E8(void *, void (*)(void *), void *);
extern s32 func_004534D0(s32 *);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern s32 func_00453C68(s32, s32, f32);
extern Sound *func_00453EB0(s16);
extern void func_004737F0(Moby *, s32, f32);
extern void func_00473868(Moby *, s32, s32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern void func_004796C8(Moby *, f32 *, f32 *, f32, f32, f32);
extern void func_004E1AE8(s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_L00_005EE7E8(Moby *, f32 *, f32 *, f32, f32, f32);
extern void func_L01_00599C28(void *, vu0_q, vu0_q *, vu0_q *);
extern s32 func_L07_004B5CA8(Moby *);
extern void func_L07_004B67C8(Moby *);
extern void func_L07_004B69B8(Moby *);
extern void func_L07_004B6BA8(void *);
extern void func_L07_0053F738(Moby *, s32);
extern void func_L07_0053F8C0(Moby *, vu0_q *, vu0_q *, s32, f32);

/* *out = *in. */
static __inline__ void vec_copy(vu0_q *out, const vu0_q *in) {
    *out = *in;
}

/* Whether this is the first update in the state. */
static __inline__ s32 first_frame(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ s32 is_triggered(Moby *moby) {
    return moby->fBE & 4;
}

static __inline__ f32 distance_xy(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(*a, *b))), saved));
}

/* Stops the sound if the object still owns it. */
static __inline__ void stop_sound(Moby *moby, s32 *handle) {
    Sound *sound = func_00453EB0(*handle);

    if (sound != 0 && moby == sound->owner && sound->active != 0) {
        func_004E1AE8(*handle);
        *handle = -1;
    }
}

/* The place of a cuboid. */
static __inline__ vu0_q *cuboid_pos(s32 i) {
    return &D_002226A0[i].pos;
}

/* Whether the hero stands close under the platform on its way to the cuboid. */
static __inline__ s32 hero_below(Moby *moby, Vars *vars) {
    s32 under = 0;

    if (vec_z(moby->pos) >= vu0_lane_z(*cuboid_pos(vars->cuboid))) {
        if (distance_xy(&moby->pos, &D_0021E678->pos) < 3.5f) {
            if (((f32 *)&D_0021E678->pos)[2] < ((f32 *)&moby->pos)[2]) {
                if (((f32 *)&moby->pos)[2] < ((f32 *)&D_0021E678->pos)[2] + 3.0f) {
                    under = 1;
                }
            }
        }
    }
    return under;
}

/* The same on the way back, by the height the platform had last. */
static __inline__ s32 hero_below_last(Moby *moby, Vars *vars) {
    s32 under = 0;

    if (vars->last_z >= vu0_lane_z(vars->start_pos)) {
        if (distance_xy(&moby->pos, &D_0021E678->pos) < 3.5f) {
            if (vu0_lane_z(D_0021E678->pos) < vars->last_z) {
                if (vars->last_z < vu0_lane_z(D_0021E678->pos) + 3.0f) {
                    under = 1;
                }
            }
        }
    }
    return under;
}

/* Update of a platform that moves between its own place and a cuboid when it is triggered, when the hero has stood on
 * it for a while or when he is at the other end. It waits above a hero who stands under it. */
void func_L07_004B5DC8(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q prev_pos = moby->pos;
    Vec prev_rot;
    s32 ready;
    s32 other_end;
    s32 under;

    prev_rot = *(Vec *)&moby->rot;
    if (D_0021E678->ground == moby && D_0021E678->ground_frames >= 2 && D_0021E678->f2FE <= 0) {
        vars->rider = vars->rider + 1;
    } else if (D_0021E678->ground != moby && vars->rider != 0) {
        vars->rider = vars->rider - 1;
    }
    vars->rider = vars->rider < 11 ? vars->rider : 10;
    switch (moby->state) {
    case 0:
        if (vars->cuboid == -1 && vars->anim_start == -1) {
            moby->flags |= 2;
            func_00473A88(moby, 6, -1);
            return;
        }
        vars->progress = 0.0f;
        vars->f8C |= 1;
        vars->start_pos = moby->pos;
        vars->start_rot = moby->rot;
        func_L07_0053F738(moby, vars->fBC);
        vars->triggered = 0;
        if (vars->at_end != 0) {
            if (vars->cuboid != -1) {
                vec_copy(&moby->pos, &D_002226A0[vars->cuboid].pos);
                vec_copy(&moby->rot, &D_002226A0[vars->cuboid].rot);
            }
            if (vars->anim_end != -1) {
                func_004737F0(moby, vars->anim_end, 0.0f);
            }
            func_00473A88(moby, 3, -1);
            vars->fD0 = 0.0f;
            vars->fD4 = 0.0f;
            vars->fD8 = 0.0f;
            vars->fDC = 0.0f;
        } else {
            if (vars->anim_start != -1) {
                func_004737F0(moby, vars->anim_start, 0.0f);
            }
            func_00473A88(moby, 1, -1);
        }
        vars->last_z = ((f32 *)&moby->pos)[2];
        break;
    case 1:
        ready = 1;
        if (moby->f55 & 2) {
            if (vars->anim_start != -1 && moby->anim != vars->anim_start) {
                func_00473868(moby, vars->anim_start, 5, 0.0f);
            } else {
                moby->f48 = 0;
            }
        }
        if (vars->anim_start != -1 && moby->anim != vars->anim_start) {
            ready = 0;
        }
        other_end = func_L07_004B5CA8(moby) == 0;
        if (ready && vars->triggered == 0 && (is_triggered(moby) || other_end || vars->rider >= 10)) {
            vars->triggered = 1;
            if (vars->anim_leave_start != -1 && moby->anim != vars->anim_leave_start) {
                func_00473868(moby, vars->anim_leave_start, 5, 0.0f);
            }
            func_00473A88(moby, 2, -1);
        } else if (!is_triggered(moby) && vars->rider == 0) {
            vars->triggered = 0;
        }
        func_L07_004B69B8(moby);
        break;
    case 2:
        if (first_frame(moby)) {
            if (vars->looped != 0) {
                vars->handle = func_004E1F90(vars->sound, 4, moby);
            } else {
                func_004E1F90(vars->sound, 0, moby);
            }
        }
        under = hero_below(moby, vars);
        if (under == 0) {
            f32 step = vars->progress + 1.0f / vars->frames;

            vars->progress = fmin_asm(step, 1.0f);
            func_L07_0053F8C0(moby, &vars->start_pos, &vars->start_rot, vars->cuboid,
                              (1.0f - func_00453928(vars->progress * 3.1415927f)) * 0.5f);
            if (moby->f55 & 2) {
                if (vars->anim_end != -1 && moby->anim != vars->anim_end) {
                    func_00473868(moby, vars->anim_end, 5, 0.0f);
                } else {
                    moby->f48 = 0;
                }
            }
        }
        vars->last_z = vu0_lane_z(moby->pos);
        if (vars->progress >= 1.0f) {
            if (vars->looped != 0) {
                stop_sound(moby, &vars->handle);
            }
            vars->progress = 1.0f;
            if (vars->one_way != 0) {
                func_00473A88(moby, 5, -1);
            } else {
                func_00473A88(moby, 3, -1);
            }
        }
        break;
    case 3:
        ready = 1;
        if (moby->f55 & 2) {
            if (vars->anim_end != -1 && moby->anim != vars->anim_end) {
                func_00473868(moby, vars->anim_end, 5, 0.0f);
            } else {
                moby->f48 = 0;
            }
        }
        if (vars->anim_end != -1 && moby->anim != vars->anim_end) {
            ready = 0;
        }
        other_end = func_L07_004B5CA8(moby) == 1;
        if (ready && vars->triggered == 0 && (is_triggered(moby) || other_end || vars->rider >= 10)) {
            vars->triggered = 1;
            if (vars->anim_leave_end != -1 && moby->anim != vars->anim_leave_end) {
                func_00473868(moby, vars->anim_leave_end, 5, 0.0f);
            }
            func_00473A88(moby, 4, -1);
        } else if (!is_triggered(moby) && vars->rider == 0) {
            vars->triggered = 0;
        }
        break;
    case 4:
        if (first_frame(moby)) {
            if (vars->looped != 0) {
                vars->handle = func_004E1F90(vars->sound, 4, moby);
            } else {
                func_004E1F90(vars->sound, 0, moby);
            }
        }
        under = hero_below_last(moby, vars);
        if (under == 0) {
            f32 step = vars->progress - 1.0f / vars->frames;

            vars->progress = fmax_asm(step, 0.0f);
            func_L07_0053F8C0(moby, &vars->start_pos, &vars->start_rot, vars->cuboid,
                              (1.0f - func_00453928(vars->progress * 3.1415927f)) * 0.5f);
            vars->last_z = ((f32 *)&moby->pos)[2];
            if (moby->f55 & 2) {
                if (vars->anim_start != -1 && moby->anim != vars->anim_start) {
                    func_00473868(moby, vars->anim_start, 5, 0.0f);
                } else {
                    moby->f48 = 0;
                }
            }
        }
        if (vars->progress <= 0.0f) {
            if (vars->looped != 0) {
                stop_sound(moby, &vars->handle);
            }
            if (vars->one_way != 0) {
                func_00473A88(moby, 5, -1);
            } else {
                func_00473A88(moby, 1, -1);
            }
        }
        break;
    case 5:
        moby->flags |= 2;
        break;
    }
    func_L00_005EE7E8(moby, &vars->fD0, &vars->fD4, 0.1f, 0.05f, vars->last_z);
    func_004796C8(moby, &vars->fD8, &vars->fDC, 0.05f, 0.02f, 0.02f);
    if (func_004534D0(&vars->timer)) {
        vars->timer = 60;
    }
    moby->color = func_00453C68(0x80B0B000, 0x80303000, func_00453940((f32)vars->timer * 6.2831855f / 60.0f) * 0.5f + 0.5f);
    func_L07_004B67C8(moby);
    func_004493E8(&D_00222398, func_L07_004B6BA8, moby);
    if (moby->state < 5) {
        func_L01_00599C28(vars->motion, vu0_sub_xyz(moby->pos, prev_pos), (vu0_q *)&prev_rot, &moby->rot);
    }
}
