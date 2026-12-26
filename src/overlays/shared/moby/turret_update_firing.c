/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x130];
    vu0_q target_position;
    u8 pad140[4];
    void *anim_source;
    u8 pad148[0x258 - 0x148];
    s32 side;
    s32 delay;
} Vars;

typedef struct {
    u8 pad00[0x54];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0xAC - 0x56];
    Vars *vars;
    u8 padB0[2];
    s16 fB2;
    u8 padB4[0xC];
    vu0_q fC0;
} Moby;

typedef struct {
    s32 f00[10];
    f32 rate;
    s32 f2C[3];
} Stats;

extern void moby_set_anim_frame(void *, s32, f32);
extern s32 anim_passed_frame_mp(void *, f32);
extern void moby_set_anim(void *, s32, s32, f32);
extern f32 difficulty_scale_value(f32);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern void turret_fire_projectile(Moby *, vu0_q *, u32, s32, s32, s32);
extern Stats *func_L00_00701468(s32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), ones);
    return vu0_read_x(saved[0]);
}

#define RESIZE(v, length, held, ones, out)                                                               \
    {                                                                                                    \
        vu0_q saved[2];                                                                                  \
        vu0_q sum;                                                                                       \
        s32 q, bits;                                                                                     \
                                                                                                         \
        vu0_resize_begin(&v, length, vu0_sum_lo_xyz(vu0_mul(out, out), ones), held, out, sum, q);        \
        saved[0] = sum;                                                                                  \
        bits = vu0_low_word(sum);                                                                        \
        if (bits) {                                                                                      \
            vu0_resize_product(out, held, q)                                                             \
        } else {                                                                                         \
            out = vu0_clear_xyz(out);                                                                    \
        }                                                                                                \
    }

/* Fires from one hand after the other at a target while one is in reach, and sets the wait until the next shot. */
void turret_update_firing(Moby *moby, s32 active, s32 fast) {
    Vars *vars = moby->vars;

    if (active == 0) {
        if (moby->anim_flags & 2) {
            moby_set_anim_frame(moby, 2, 0.0f);
        }
        vars->delay = -1;
        return;
    }
    if (vars->delay < 0) {
        vars->delay = 0;
    }
    if (anim_passed_frame_mp(vars->anim_source, 1.0f) || anim_passed_frame_mp(vars->anim_source, 7.0f)) {
        vu0_q m[4];
        vu0_q way;
        f32 speed, along;
        vu0_q aim, first, second;

        if (moby->anim_id != (vars->side ^ 1)) {
            moby_set_anim(moby, vars->side ^ 1, 4, 4.0f);
        }
        speed = difficulty_scale_value(1.0f);
        moby_joint_world_matrix(moby, vars->side + 2, m);
        aim = vu0_sub_xyz(vars->target_position, m[3]);
        way = aim;
        first = vu0_ones();
        along = dot(aim, m[0], first);
        second = first;
        if (along > 0.0f) {
            RESIZE(aim, speed, first, second, aim)
            way = aim;
        } else {
            RESIZE(moby->fC0, speed, second, first, aim)
            way = aim;
        }
        turret_fire_projectile(moby, &way, 0xFFFFFFFF, vars->side, -1, moby->fB2);
        if (fast) {
            Stats stats = *func_L00_00701468(3);

            vars->delay = 8.0f / stats.rate;
        } else {
            vars->delay = 8;
        }
    }
}
