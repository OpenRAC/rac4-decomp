/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    f32 offset[3];
    u8 pad3C[0x70];
    struct Vars *vars;
    u8 padB0[8];
    struct Moby *parent;
} Moby;

typedef struct Vars {
    u8 pad0[0x30];
    Moby *targets[1];
} Vars;

typedef struct {
    s16 f0;
    u8 f2;
    u8 f3;
    Moby *owner;
    u8 pad8[8];
    f32 offset[3];
} EffectVars;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[4];
    f32 size;
    vu0_q position;
    EffectVars vars;
} Effect;

extern s32 rand_below(s32);
extern Effect *particle_type_62_spawn(vu0_q *, s32, s32, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Ties an effect to the moby, or to its parent, and keeps its place relative to it. */
static __inline__ void attach(Effect *effect, Moby *moby) {
    if (effect != 0) {
        EffectVars *vars = &effect->vars;
        Moby *owner;
        vu0_q offset;

        owner = moby->state == 2 ? moby : moby->parent;
        vars->owner = owner;
        offset = vu0_sub_xyz(vu0_from_quad(effect->position), owner->position);
        vec_unpack(vars->offset, offset);
        effect->color = 0x40808080;
        effect->size = 10000.0f;
    }
}

/* Starts a glow at a point of the moby; in state 3 a second one, pushed out from the moby's target. */
void spark_glow_particle_spawn(Moby *moby, vu0_q *position, s32 life, s32 slot) {
    Vars *vars = moby->vars;

    attach(particle_type_62_spawn(position, life, 2, 0), moby);
    if (moby->state == 3) {
        Moby *target = vars->targets[slot];
        if (target != 0) {
            f32 *offset = target->offset;
            *position = vu0_sub_xyz(*position, vu0_scale_xyz(join(vu0_load_pair(offset[0], offset[1]), vu0_load_pair(offset[2], 0)),
                                                             vu0_const_x(0xBF000000)));
        }
        attach(particle_type_62_spawn(position, life - rand_below(2), 2, 0), moby);
    }
}
