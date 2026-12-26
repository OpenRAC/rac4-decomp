#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q origin;
    s32 owner;
    s32 life;
    f32 scale;
    s16 timer;
    s16 opacity;
} DomeVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 opacity;
    u8 pad24[0x30 - 0x24];
    u8 update_dist;
    u8 drawn;
    s16 draw_dist;
    u8 pad34[0x70 - 0x34];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    DomeVars *vars;
    u8 padB0[0x40];
    vu0_q rotation;
} Moby;

extern Moby *moby_spawn_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void moby_set_rgb_pal(Moby *, s32, s32, s32);
extern void moby_update_bounds(Moby *);

/* Spawns an explosion's dome: turned at random on all three axes, tinted, for life ticks. */
Moby *func_00414128__pal(f32 scale_factor, s32 owner, vu0_q *place, vu0_q *origin, s32 life, u8 r, u8 g, u8 b, u8 opacity)
{
    Moby *moby;
    DomeVars *vars;
    vu0_q rotation;
    f32 x, y, z;

    moby = moby_spawn_pal(0x70, 0x80);
    if (moby != 0) {
        vars = moby->vars;
        x = rand_range_pal(-3.1415927f, 3.1415927f);
        y = rand_range_pal(-3.1415927f, 3.1415927f);
        z = rand_range_pal(-3.1415927f, 3.1415927f);
        rotation = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        moby->state = 0;
        moby->opacity = opacity;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        moby->drawn = 1;
        moby_set_rgb_pal(moby, r, g, b);
        vars->scale = moby->scale * scale_factor;
        moby->scale = 0.0f;
        vars->owner = owner;
        moby->position = *place;
        vars->origin = *origin;
        moby->rotation = rotation;
        vars->life = life;
        vars->timer = vars->life - 3;
        moby->scale = (f32)(life - vars->timer) * vars->scale / (f32)life;
        vars->opacity = opacity;
        moby_update_bounds(moby);
    }
    return moby;
}
