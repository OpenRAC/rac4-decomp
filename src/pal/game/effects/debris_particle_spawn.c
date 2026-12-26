/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/pal/game.h"

typedef int vu0_q __attribute__((mode(TI)));

typedef struct {
    vu0_q velocity;
    f32 angle0, angle1;
    s16 life0, life1;
    s16 start_size, end_size;
    u32 colors[4];
    s32 type;
    s32 owner;
    s32 target;
    s16 f3C, f3E;
} DebrisParticleVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3];
    u8 alpha;
    u8 pad24[0xC];
    u8 f30;
    u8 f31;
    s16 f32;
    u8 pad34[0x2C];
    void *tint_color;
    u8 pad64[0xC];
    f32 scale;
    u8 pad74[0x38];
    DebrisParticleVars *vars;
} Moby;

extern u8 *moby_spawn_pal(s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void moby_set_rgb_pal(void *, s32, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern void moby_update_bounds(void *);

Moby *debris_particle_spawn(vu0_q *pos, vu0_q *vel, s32 life, s32 type, s32 owner, void *callback, const u32 *colors, s32 target, f32 scale, f32 size, s16 a9, s16 a10) STACK_ARGS;

/* Spawns a particle moby with random spin, the given colours and lifetime. */
Moby *debris_particle_spawn(vu0_q *pos, vu0_q *vel, s32 life, s32 type, s32 owner, void *callback,
                    const u32 *colors, s32 target, f32 scale, f32 size, s16 a9, s16 a10)
{
    Moby *moby = (Moby *)moby_spawn_pal(0x1A50, 0x80);
    DebrisParticleVars *vars;
    s32 start, end;

    if (moby != 0) {
        vars = moby->vars;
        moby->f30 = 0xFF;
        moby->f32 = 0xFF;
        moby->f31 = 1;
        moby->alpha = 0x80;
        vars->owner = owner;
        vars->target = target;
        moby->scale *= scale;
        vars->f3C = a9;
        vars->f3E = a10;
        if (colors != 0) {
            copy_aligned(vars->colors, colors, 0x10);
        } else {
            vars->colors[0] = 0x2FFFFFFF;
            vars->colors[1] = 0x2F808080;
            vars->colors[2] = 0x2FC0C0C0;
            vars->colors[3] = 0x2F404040;
        }
        moby_set_rgb_pal(moby, 0x7F, 0x7F, 0x7F);
        moby->position = *pos;
        vars->velocity = *vel;
        vars->angle0 = rand_range_pal(0.12566371f, 0.25132743f);
        vars->angle1 = rand_range_pal(0.12566371f, 0.25132743f);
        vars->life0 = life;
        vars->life1 = life;
        vars->type = type;
        if (type == 3) {
            vars->type = rand_below_pal(3);
        }
        start = moby->scale * 128.0f;
        end = size * 128.0f;
        vars->end_size = end;
        vars->start_size = start;
        moby->tint_color = callback;
        moby_update_bounds(moby);
    }
    return moby;
}
