/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} MobyClass;

typedef struct {
    u8 pad0[0x60];
    vu0_q f60;
    s32 f70;
    f32 f74;
    s32 f78;
    Moby *f7C;
    u8 pad80[0x8C - 0x80];
    f32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    MobyClass *f24;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    void *fAC;
    u8 padB0[8];
    Moby *fB8;
    s16 fBC;
    u8 fBE;
    u8 padBF;
    vu0_q fC0[3];
    f32 fF0[4];
};

typedef struct {
    u8 pad0[0x618];
    Moby *f618;
} OwnerVars;

typedef struct {
    s32 f0[4];
} Times;

extern Times D_00222768;
extern s32 D_00222A98;
extern s32 D_00222B50[2];
extern vu0_q coll_normal;
extern u8 *D_002989B4[];

extern void explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick(s32 *);
extern f32 angle_add(f32, f32);
extern void moby_delete(Moby *);
extern void moby_update_bounds(Moby *);
extern s32 rand_int(s32, s32);
extern void func_00472798(vu0_q *, f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void shadow_blob_add(Moby *, f32, f32);
extern void moby_update_tint(void *, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 sound_play_class_on_moby(s32, s32, Moby *, s32);
extern vu0_q func_004FE0E0(vu0_q, vu0_q);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern Moby *moby_1c9e_spawn(Moby *, vu0_q *, f32, f32, s32, f32, f32, f32, u8, u8, s16, s16, vu0_q *);
extern void *func_L01_00485B28(void *, vu0_q *, vu0_q *, s32, f32, f32, f32, f32);
extern void func_L01_0050C1F0(Moby *, s32);
extern void func_L01_0050C238(Moby *, vu0_q, vu0_q);
extern void func_L01_0050CE48(Moby *);

/* Three rows from three angles. */
static __inline__ void euler_rows(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes, xy;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->fC0[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->fC0[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    moby->fC0[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* Throws the speed back from the surface that was hit; half of it is lost. */
static __inline__ void bounce(Vars *vars) {
    vars->f60 = vu0_from_quad(func_004FE0E0(vars->f60, coll_normal));
    vars->f60 = vu0_scale_xyz(vars->f60, vu0_const_x(0x3F000000));
}

/* Adds to a point's height. */
static __inline__ void raise(vu0_q *p, vu0_q by) {
    *p = vu0_add_z(*p, by);
}

/* Whether the object is at or under a height. */
static __inline__ s32 is_below(Moby *moby, f32 height) {
    return vec_z(moby->f10) < height;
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

/* Whether the fuse has run out, or is about to with the object near the ground. */
static __inline__ s32 is_over(Moby *moby, Vars *vars, f32 height) {
    s32 over = 0;

    if ((vars->f78 < 30 && vu0_load_f(&((f32 *)&moby->f10)[2]) < height + 0.35f) || vars->f78 <= 0) {
        over = 1;
    }
    return over;
}

/* Updates a thrown charge: it flies, bounces off what it hits and beeps until its fuse runs out; then it blows up at
 * once, or lies on the ground, sends out waves at set times and is removed. */
void func_L01_0050C4B8(Moby *moby) {
    Vars *vars = moby->fAC;
    f32 height;

    shadow_blob_add(moby, 0.5f, 0.0f);
    moby_update_tint(moby, 0);
    if (moby->f31 != 0) {
        vu0_q offset;
        vu0_q place;
        u8 *spark;

        func_00472798(&offset, 0.0125f, 0.025f);
        place = vu0_add_xyz(vu0_scale_xyz(offset, vu0_const_x(0x40200000)), moby->f10);
        spark = particle_type_61_spawn(&place, (vu0_q *)D_00222B50, rand_int(10, 30), 0x4080FF, rand_int(-1, -3), 0x7F, 0,
                                  63000.004f, 126000.01f, 0.0016666667f, 0);
        if (spark != 0) {
            spark[3] = 0x48;
            spark[2] = *D_002989B4[0];
        }
    }
    switch (moby->f20) {
    case 0: {
        vu0_q next;
        s32 held = vars->f7C && vars->f7C->f98;

        moby->fF0[0] = angle_add(moby->fF0[0], 0.06981318f);
        moby->fF0[1] = angle_add(moby->fF0[1], 0.18907733f);
        moby->f10 = vu0_add_xyz(moby->f10, vars->f60);
        vars->f60 = vu0_add_z(vars->f60, vu0_float_x(-vars->f74));
        next = vu0_add_xyz(moby->f10, vars->f60);
        if (held) {
            vars->f7C->f98 = 0;
        }
        if (moby->fB8 && moby->fB8->fBC == 0x2510) {
            OwnerVars *owner = moby->fB8->fAC;

            if (owner && owner->f618) {
                owner->f618->f98 = 0;
                moby_update_bounds(owner->f618);
            }
        }
        if (coll_test_line(&moby->f10, &next, 0, moby, 0)) {
            if (vars->f70) {
                if (vars->f90) {
                    if (vars->f98 == 0) {
                        sound_play_class_on_moby(18, 0, moby, 0x2510);
                    } else if (vars->f98 == 1) {
                        sound_play_class_on_moby(19, 0, moby, 0x2510);
                    } else if (vars->f98 >= 2) {
                        sound_play_class_on_moby(20, 0, moby, 0x2510);
                    }
                    vars->f98++;
                    vars->f9C = 12;
                }
                bounce(vars);
            } else {
                vars->f78 = vars->f78 <= 120 ? vars->f78 : 120;
                bounce(vars);
            }
        }
        if (held) {
            vars->f7C->f98 = vars->f7C->f24->f10;
        }
        if (moby->fB8 && moby->fB8->fBC == 0x2510) {
            OwnerVars *owner = moby->fB8->fAC;

            if (owner && owner->f618) {
                owner->f618->f98 = owner->f618->f24->f10;
                moby_update_bounds(owner->f618);
            }
        }
        height = collision_ground_height(moby->f10, 0, 0, 0.5f, 32.0f) + 0.16f;
        if ((u8)is_below(moby, height)) {
            moby->f10 = vu0_set_z(moby->f10, vu0_float_x(height));
        }
        timer_tick(&vars->f78);
        if ((u8)is_over(moby, vars, height)) {
            func_L01_0050C1F0(moby, 1);
        }
        break;
    }
    case 1:
        if (vars->f70) {
            explosion_spawn(moby->f10, 0, 25, 20, 20, 20, 45, 2, 0.8f, 0.0f, 5.0f, 1.0f,
                          0, 1, 0, 0, 0, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
        } else {
            moby_1c9e_spawn(moby->fB8, &moby->f10, 1.0f, 2.0f, 0x100, (u8)vars->f8C, 1.0f, 14.6f, 0x7F, 0, 100, 150, NULL);
            func_L01_0050C238(moby, moby->fC0[0], moby->fC0[2]);
        }
        if (vars->f90 == 0) {
            sound_play_moby(0, 0, moby);
        } else {
            sound_play_class_on_moby(10, 0, moby, 0x2510);
        }
        if (vars->f90 == 0) {
            moby_delete(moby);
        } else {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2: {
        Times times = D_00222768;
        s32 i;

        if (enter_state(moby)) {
            vars->f94 = 20;
            *(vu0_q *)moby->fF0 = *(vu0_q *)D_00222B50;
            euler_rows(moby, moby->fF0);
        }
        height = collision_ground_height(moby->f10, 0, 0, 0.5f, 32.0f) + 0.16f;
        if ((u8)is_below(moby, height)) {
            moby->f10 = vu0_set_z(moby->f10, vu0_float_x(height));
        } else {
            moby->f10 = vu0_sub_z(moby->f10, vu0_const_x(0x3C888889));
        }
        for (i = 0; i < 4; i++) {
            if (vars->f94 - times.f0[i] >= -2 && vars->f94 - times.f0[i] <= 2) {
                if (vars->f94 == times.f0[i]) {
                    sound_play_class_on_moby(2, 0, moby, 0x2510);
                }
                callback_list_append(&D_00222A98, func_L01_0050CE48, moby);
            }
        }
        if (timer_tick(&vars->f94)) {
            vu0_q place = moby->f10;

            raise(&place, vu0_const_x(0x3F000000));
            func_L01_00485B28(moby, (vu0_q *)D_00222B50, &place, 1, 1.0f, 15.0f, 40.0f, vars->f8C);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 3:
        if (enter_state(moby)) {
            vars->f94 = 1000;
            moby->f34 |= 0x41;
        }
        if (timer_tick(&vars->f94)) {
            moby_delete(moby);
        }
        break;
    }
}
