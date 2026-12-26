#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 path;
    f32 distance;
    f32 speed;
    f32 xC;
    s32 x10;
    s32 owner;
} PathParticleVars;

typedef struct {
    char pad0[0x4];
    s32 color;
    char pad8[0xA - 0x8];
    s16 life;
    char padC[0x10 - 0xC];
    u128 position;
    PathParticleVars sub;
} Obj;

extern u8 hit_mobys[];

extern void spline_get_point_at_distance(s32, s32 *, s32 *, u128 *, f32, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern s32 color_from_floats(f32, f32, f32, f32);
extern s32 coll_test_sphere(u128 *, s32, s32, s32, f32);
extern void moby_damage_queue_list(s32, u128, u8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Advances a particle along a path, fades it in over its first frames of remaining time below
   6.25, and hits whatever is within 0.15 of it on behalf of its owner. */
void particle_update_damaging_path(Obj *o) {
    PathParticleVars *vars = &o->sub;
    s32 a;
    s32 b;
    f32 time_left;
    s32 hit_count;

    vars->distance += vars->speed;
    spline_get_point_at_distance(vars->path, &a, &b, &o->position, vars->distance, vars->xC);
    if (timer_tick_short(&o->life) != 0) {
        particle_free(o);
        return;
    }
    time_left = o->life;
    if (time_left < 6.25f) {
        o->color = color_from_floats(0.7f, 0.7f, 0.7f, time_left * 0.08f / 6.25f);
    }
    hit_count = coll_test_sphere(&o->position, 0x1000, vars->owner, 0, 0.15f);
    moby_damage_queue_list(vars->owner, o->position, hit_mobys, hit_count, 0, 0x80801, 2, 1, -1, 2.0f, 1.0f, 1.0f);
}
