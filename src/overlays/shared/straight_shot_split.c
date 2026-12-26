/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 pad0[0x2EF0];
    struct Moby *moby;
} Player;

typedef struct {
    vu0_q direction;
    u8 pad10[0x14];
    f32 damage;
    s32 flags;
    u8 pad2C[4];
    Player *player;
    u8 pad34[4];
    u8 state;
    u8 pad39;
    u8 f3A;
    u8 level;
    f32 speed;
    u8 pad40[0xC];
    s32 time;
    u8 pad50[0x48];
    s32 f98;
    s32 alpha;
} StraightShotVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    StraightShotVars *vars;
} Moby;

extern f32 rand_range_signed(f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern Moby *straight_shot_spawn(Moby *, Player *, const vu0_q *, const vu0_q *, f32, s32, s32, s32, s32, s32);

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* What a shot hands on to the two it splits into. */
static __inline__ void inherit(Moby *shot, StraightShotVars *vars) {
    if (shot != 0) {
        StraightShotVars *to = shot->vars;

        to->state = vars->state;
        to->f98 = vars->f98;
        to->alpha = vars->alpha;
        to->time = vars->time;
    }
}

/* Splits a player's shot into two of the next level, which leave to both sides and a little upwards. */
void straight_shot_split(Moby *moby) {
    StraightShotVars *vars = moby->vars;

    if (vars->f3A == 0 && (u32)(vars->level - 1) < 4) {
        Vector position;
        Vector up, way;
        vu0_q xy;
        f32 rise;

        position.q = moby->position;
        xy = vu0_pair_const_q(0, 0);
        up.q = vu0_join(xy, vu0_pair_const_q(0x3F800000, 0));
        if (vars->player != 0) {
            way.q = cross(up.q, vars->direction);
            way.q = vector_lerp(way.q, vu0_neg_xyz(vars->direction), 0.25f);
            vu0_normalize(&way.q);
            rise = rand_range_signed(0.0f, 0.1f);
            way.q = vu0_add_z(way.q, vu0_float_x(rise));
            vu0_normalize(&way.q);
            way.q = vu0_scale_xyz(way.q, vu0_load_x(vars->speed));
            inherit(straight_shot_spawn(vars->player->moby, vars->player, &position.q, &way.q, vars->damage, vars->flags,
                                      0, 0, 0, vars->level + 1), vars);

            way.q = vu0_neg_xyz(cross(up.q, vars->direction));
            way.q = vector_lerp(way.q, vu0_neg_xyz(vars->direction), 0.25f);
            vu0_normalize(&way.q);
            rise = rand_range_signed(0.0f, 0.1f);
            way.q = vu0_add_z(way.q, vu0_float_x(rise));
            vu0_normalize(&way.q);
            way.q = vu0_scale_xyz(way.q, vu0_load_x(vars->speed));
            inherit(straight_shot_spawn(vars->player->moby, vars->player, &position.q, &way.q, vars->damage, vars->flags,
                                      0, 0, 0, vars->level + 1), vars);
        }
    }
}
