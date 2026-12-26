/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 target;
    s32 trail_head;
    u8 pad08[8];
    vu0_q normal;
    vu0_q trail[1];
} ChainBoltStrikeVars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    ChainBoltStrikeVars *vars;
    u8 padB0[8];
    struct Moby *owner;
} Moby;

extern s32 D_221280[2];
extern void moby_damage_queue_hit_pal(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, s32, s32, s32, s32, s32, f32, f32, f32);

static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* A shot strikes something: hurts it, throws sparks to both sides of the surface and ends the shot's trail. */
void chain_bolt_strike(Moby *moby, Moby *target) {
    ChainBoltStrikeVars *vars = moby->vars;

    moby_damage_queue_hit_pal(target, moby->owner, 0x9800, moby->pos, vars->normal, 100.0f);
    effect_spawn_spark_burst(D_221280, moby->pos, vars->normal, 0x20, 0, 0, 0, 0, 0.2f, 0.20000002f, 0.0f);
    effect_spawn_spark_burst(D_221280, moby->pos, vu0_neg_xyz(vars->normal), 0x20, 0, 0, 0, 0, 0.2f, 0.20000002f, 0.0f);
    set_w(&vars->trail[vars->trail_head], vu0_w_bits(0x3F800000));
}
