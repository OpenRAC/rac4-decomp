/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q velocity;
    vu0_q start;
    vu0_q end;
    f32 damage;
} BeamVars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha23;
    u8 pad24[0x0C];
    u8 alpha;
    u8 drawn;
    s16 range;
    u16 mode;
    u8 pad36[2];
    u64 light;
    u8 pad40[8];
    s32 f48;
    u8 pad4C[0x1E];
    s16 state_frames;
    u8 pad6C[0x40];
    BeamVars *vars;
    u8 padB0[8];
    struct Moby *parent;
    u8 padBC[0x34];
    vu0_q fF0;
} Moby;

extern Moby *moby_spawn(s32 classId, s32 size);

/* Spawns a beam at position with the given velocity and damage, owned by parent. */
Moby *func_L01_004AB8E0(Moby *parent, vu0_q *velocity, vu0_q *position, s32 variant, f32 damage) {
    Moby *beam = moby_spawn(0x1939, 0x80);
    if (beam != 0) {
        BeamVars *vars;
        beam->alpha = 0xFF;
        beam->range = 0xFF;
        vars = beam->vars;
        beam->state = 0;
        beam->drawn = 1;
        beam->light = parent->light;
        beam->position = *position;
        vars->velocity = *velocity;
        vars->start = *position;
        vars->end = *position;
        vars->end = vu0_set_w(vars->end, vu0_w_bits(0x3DCCCCCD));
        vars->start = vu0_set_w(vars->start, vu0_w_bits(0x3F800000));
        beam->state_frames = 0;
        beam->f48 = 0;
        vars->velocity = vu0_set_w(vars->velocity, vu0_w_float((f32)variant));
        beam->parent = parent;
        vars->damage = damage;
        beam->alpha23 = 0x80;
        beam->mode |= 0x100;
        beam->fF0 = 0;
    }
    return beam;
}
