#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q direction;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    u8 pad54[0x1C];
    s16 f70;
    u8 pad72[2];
    f32 f74;
    u8 pad78[8];
} ImpactTrailEffect;

extern ImpactTrailEffect shot_trail_effect_defaults;
extern f32 rand_range(f32 a0, f32 a1);
extern void shatter_explosion_spawn_simple(ImpactTrailEffect *arg0, s32 arg1);

/* Sets the eight short timing and range members of a trail. */
static inline void setTrailRanges(ImpactTrailEffect *fx, s16 f46, s16 f3E, s16 f3C, s16 f44)
{
    fx->f46 = f46;
    fx->f44 = f44;
    fx->f42 = 15;
    fx->f40 = 25;
    fx->f4A = 15;
    fx->f48 = 25;
    fx->f3E = f3E;
    fx->f3C = f3C;
}

/* Start a trail at the supplied position, using the level template. */
void shot_impact_trail_spawn(vu0_q pos, s32 unused, vu0_q dir)
{
    ImpactTrailEffect trail;

    trail = shot_trail_effect_defaults;
    trail.f38 = rand_range(0.1f, 0.25f);
    trail.f34 = 0.4f;
    trail.direction = dir;
    trail.f74 = 1.4f;
    trail.position = pos;
    trail.f30 = 10.0f;
    trail.f70 = 2;
    trail.f4C = 5.0f;
    setTrailRanges(&trail, 5, 4, 6, 10);
    trail.f50 = 1.0f;
    shatter_explosion_spawn_simple(&trail, 2);
}
