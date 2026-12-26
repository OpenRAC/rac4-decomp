/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 p0[0x18];
    f32 ground_height;
    f32 fall_speed;
    s32 delay_frames;
} PooledMobyVars;

typedef struct {
    u8 p0[0x10];
    union {
        vu0_q q;
        f32 f[4];
    } pos;
    u8 state;
    u8 p21[2];
    u8 alpha;
    u8 p24[0xAC - 0x24];
    PooledMobyVars *vars;
    u8 pB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

extern void pooled_moby_init(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern s32 rand_int_pal(s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 timer_tick_pal(s32 *);
extern void pooled_moby_burst(Moby *);
extern void func_00474368(Moby *, s32, s32);

/* Whether this is the first update since the last change of state. */
static __inline__ s32 is_first(Moby *moby) {
    u8 flags = moby->fBE;

    if ((flags ^ 1) & 1) {
        moby->fBE = flags | 1;
        return 1;
    }
    return 0;
}

/* Whether a height is above the ground. */
static __inline__ s32 is_above(f32 height, PooledMobyVars *vars) {
    s32 above = vars->ground_height < height;

    return (u8)above;
}

/* Whether the object has gone below the ground. */
static __inline__ s32 is_below(Moby *moby, PooledMobyVars *vars) {
    s32 below = vec_z(moby->pos.q) < vars->ground_height;

    return (u8)below;
}

/* Whether an object at a height lies on the ground and is no longer transparent. */
static __inline__ s32 has_landed(Moby *moby, f32 height, PooledMobyVars *vars) {
    s32 landed = 0;

    if (height <= vars->ground_height) {
        landed = (s8)moby->alpha < 0;
    }
    return (u8)landed;
}

/* Updates an object that fades in while it falls to the ground, faster every frame; once it lies there it goes to its
   next state. */
void pooled_moby_update(Moby *moby) {
    PooledMobyVars *vars;
    f32 height;

    if (moby->state == 0) {
        pooled_moby_init(moby);
    }
    vars = moby->vars;
    if (moby->state == 3) {
        if (is_first(moby)) {
            sound_play_moby_pal(0, 0, moby);
            vars->ground_height = 0.0f;
            vars->fall_speed = 0.40000004f;
            vars->delay_frames = rand_int_pal(0, 0x21);
        }
        if (vars->ground_height <= 0.0f) {
            f32 ground = collision_ground_height(moby->pos.q, 0, 0, 0.5f, 32.0f);

            if (ground > 0.0f) {
                vars->ground_height = ground;
            }
        }
        if (timer_tick_pal(&vars->delay_frames)) {
            if (vars->fall_speed < 0.8000001f) {
                vars->fall_speed += 0.008f;
            }
            height = vec_z(moby->pos.q);
            if (is_above(height, vars)) {
                moby->pos.q = vu0_sub_z(moby->pos.q, vu0_load_x(vars->fall_speed));
                if (is_below(moby, vars)) {
                    moby->pos.q = vu0_set_z(moby->pos.q, vu0_float_x(vars->ground_height));
                }
            }
        }
        if ((s8)moby->alpha >= 0) {
            moby->alpha += 9.6f;
            if (moby->alpha > 0x80) {
                moby->alpha = 0x80;
            }
        }
        height = moby->pos.f[2];
        if (has_landed(moby, height, vars)) {
            sound_play_moby_pal(1, 0, moby);
            pooled_moby_burst(moby);
            func_00474368(moby, 4, -1);
        }
    }
}
