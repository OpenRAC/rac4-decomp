#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 path;
    f32 distance;
    f32 speed;
    f32 xC;
    s32 x10;
    s32 owner;
} PathVars;

typedef struct {
    char pad0[0x4];
    s32 color;
    char pad8[0xA - 0x8];
    s16 life;
    char padC[0x10 - 0xC];
    u128 position;
    PathVars sub;
} Obj;

extern u8 hit_mobys[];

extern void func_L00_0061D970(s32, s32 *, s32 *, u128 *, f32, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
extern s32 color_from_floats(f32, f32, f32, f32);
extern s32 coll_test_sphere(u128 *, s32, s32, s32, f32);
extern void func_L00_005E8F58(s32, u128, u8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Advances a particle along a path, fades it in over its first frames of remaining time below
   7.5, and hits whatever is within 0.15 of it on behalf of its owner. */
void func_L00_00611A58(Obj *o) {
    PathVars *vars = &o->sub;
    s32 a;
    s32 b;
    f32 time_left;
    s32 hit_count;

    vars->distance += vars->speed;
    func_L00_0061D970(vars->path, &a, &b, &o->position, vars->distance, vars->xC);
    if (timer_tick_short(&o->life) != 0) {
        particle_free(o);
        return;
    }
    time_left = o->life;
    if (time_left < 7.5f) {
        o->color = color_from_floats(0.7f, 0.7f, 0.7f, time_left * 0.08f / 7.5f);
    }
    hit_count = coll_test_sphere(&o->position, 0x1000, vars->owner, 0, 0.15f);
    func_L00_005E8F58(vars->owner, o->position, hit_mobys, hit_count, 0, 0x80801, 2, 1, -1, 2.0f, 1.0f, 1.0f);
}
