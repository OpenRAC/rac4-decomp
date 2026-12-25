/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x31 - 0x20];
    u8 f31;
    u8 pad32[0xAC - 0x32];
    Vars *fAC;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 fF0;
} Moby;

struct Vars {
    u8 pad0[0x58];
    u8 f58;
    u8 pad59[0xF0 - 0x59];
    s16 mode;
    u8 padF2[0x10C - 0xF2];
    s32 f10C;
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x412 - 0xB0];
    s16 f412;
    u8 pad414[0x2EF0 - 0x414];
    Moby *f2EF0;
} Hero;

typedef struct {
    vu0_q f0;
    s32 f10[8];
} Damage;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
} Hit;

extern s32 game_state;
extern u8 draw_callbacks;
extern u8 draw_camera;
extern vu0_q camera_position;
extern Hit trace_result;
extern Hero *hero_pointers[];

extern void func_L01_00592CD0(Damage *, Moby *, s32, f32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, Damage *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void moby_damage_queue(Moby *, Damage *);
extern s32 func_L01_00626740(s32, void *);
extern s32 sound_play_moby(s32, s32, void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void func_L01_0044A180(void *);
extern s32 func_00452D98(void *, const vu0_q *, f32, f32);
extern s32 rand_below(s32);
extern s32 func_L01_00449E28(Moby *);
extern f32 angle_distance(f32, f32);
extern void func_L01_004493D8(Moby *, f32, f32, vu0_q, s32, s32, s32, s32, s32, s32);

static __inline__ s32 sign(f32 value) {
    return value > 0.0f ? 1 : -1;
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

static __inline__ void raise(vu0_q *v, vu0_q by) {
    *v = vu0_add_z(*v, by);
}

static __inline__ void lower(vu0_q *v, vu0_q by) {
    *v = vu0_sub_z(*v, by);
}

/* Now and then allows the effect, only while the platform is on screen and in a fitting mode and
   pose. */
static __inline__ s32 may_burst(Moby *moby, Vars *vars) {
    s32 may = 0;

    if (vars->mode != 0 && vars->mode != 5 && func_00452D98(&draw_camera, &moby->f10, 64.0f, 1.0f) != -1) {
        if ((distance(camera_position, moby->f10) > 20.0f && rand_below(4) == 0) ||
            (distance(camera_position, moby->f10) < 20.0f && rand_below(2) == 0)) {
            if (!func_L01_00449E28(moby)) {
                may = 1;
            } else if (func_L01_00449E28(moby) && angle_distance(moby->fF0, 3.1415927f) < 0.61086524f) {
                may = 1;
            }
        }
    }
    return (u8)may;
}

/* Hurts what stands near the object or right under it. */
static __inline__ void hurt(Moby *moby, Vars *vars) {
    Damage damage;
    vu0_q hit_center;
    vu0_q below_hero;
    s32 i;
    Hero *hero;

    if (sign(vec_z(vu0_neg_xyz(moby->basis[2]))) > 0) {
        hit_center = moby->f10;
        raise(&hit_center, vu0_lit_x(0.5f));
        func_L01_00592CD0(&damage, moby, 0x800, vars->f58);
        coll_test_sphere(&hit_center, 2.0f, 0, NULL, &damage);
        for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
            if (hero != NULL) {
                below_hero = hero->fA0;
                lower(&below_hero, vu0_lit_x(0.5f));
                func_L01_00592CD0(&damage, moby, 1, vars->f58);
                if (coll_test_line(&hero->fA0, &below_hero, 0, hero->f2EF0, 0) && trace_result.f18 == moby) {
                    moby_damage_queue(hero->f2EF0, &damage);
                    hero->f412 = 20;
                }
            }
        }
        if (!func_L01_00626740(1, moby)) {
            if (game_state == 1) {
                sound_play_moby(1, 0x114, moby);
            } else {
                sound_play_moby(1, 4, moby);
            }
        }
    }
}

/* Hurts what stands on or near an object that lies on its back, once, and now and then lets it burst when the player looks. */
void func_L01_00449818(Moby *moby) {
    Vars *vars = moby->fAC;

    hurt(moby, vars);
    if (moby->f31 == 0 || (vars->f10C != 0 && vars->mode == 0) || vars->mode == 2 || vars->mode == 3) {
        return;
    }
    callback_list_append(&draw_callbacks, func_L01_0044A180, moby);
    if (may_burst(moby, vars)) {
        func_L01_004493D8(moby, 1.0f, -5.0f, vu0_zero_q(), 30, 7, 5, 5, 0xFF, 0);
    }
}
