/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x1C];
    u8 *hero;
} LightBurstVars;

typedef struct {
    u8 pad0[0xAC];
    LightBurstVars *vars;
} LightBurstMoby;

extern s32 D_00222010[2];
extern vu0_q hero_light_burst_sparkle_points[];

extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles(void *, f32, f32, f32);

// Fills the 25 entries of `hero_light_burst_sparkle_points` with `vector_from_angles` points offset (xyz) by the vector at owner->f1C + 0xF0.
void hero_light_burst_seed_points(LightBurstMoby *moby)
{
    vu0_q *out = hero_light_burst_sparkle_points;
    LightBurstVars *vars = moby->vars;
    s32 i;

    for (i = 0; i < 25; i++) {
        f32 a = rand_range(0.01f, 7.0f);
        f32 b = rand_angle();
        *out = vector_from_angles(D_00222010, a, b, rand_range(0.0f, 3.1415927f));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(*out) : "0"(*out), "j"(*(vu0_q *)(vars->hero + 0xF0)));
        out++;
    }
}
