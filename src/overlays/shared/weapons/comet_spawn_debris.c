/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    s32 c[4];
} Shades;

typedef struct {
    u8 pad0[0x24];
    f32 speed;
} Shape;

typedef struct {
    u8 pad0[0x24];
    Shape *shape;
    u8 pad28[0x48];
    f32 speed;
} Debris;

f32 comet_debris_speed_scale = 0.7f;
f32 D_00221220 = 0.85f;
f32 D_00221224 = 1.55f;
s32 comet_debris_color_red = 0x1E;
s32 comet_debris_color_green = 0x1E;
s32 comet_debris_color_blue = 0x22;
s32 comet_debris_color_alpha = 0x28;
extern f32 D_00222B8C;
extern s32 D_002239D0[2];
extern Debris *debris_particle_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, Shades *, s32, s32, s32, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q vector_from_angles(void *, f32, f32, f32);

/* Throws one piece of debris from the impact point with a random velocity, in the four shades of
   the debris colour. */
void comet_spawn_debris(Moby *moby)
{
    Vars *vars = moby->vars;
    Shades shades;
    Shades defaults;
    vu0_q velocity;
    Debris *debris;
    f32 speed, yaw, pitch;
    s32 low, cheap;
    register f32 part __asm__("$f12"); /* FAKEMATCH: a pin; local-alloc serves the products of the last shade first and gives this one $f11, the disc gives $f11 to the 0.75 of the second shade. */
    register f32 part2 __asm__("$f13"); /* FAKEMATCH: a pin, as for part. */

    speed = rand_range(10.0f, 20.0f) * 0.016666668f * comet_debris_speed_scale;
    yaw = rand_angle();
    pitch = rand_range(0.43633232f, 0.7853982f);
    velocity = vector_from_angles(D_002239D0, speed, yaw, pitch);
    defaults.c[0] = ((s32)(f32)comet_debris_color_alpha << 24) | ((s32)(f32)comet_debris_color_blue << 16) | ((s32)(f32)comet_debris_color_green << 8) | (s32)(f32)comet_debris_color_red;
    defaults.c[1] = ((s32)((f32)comet_debris_color_alpha * 0.75f) << 24) | ((s32)((f32)comet_debris_color_blue * 0.75f) << 16) | ((s32)((f32)comet_debris_color_green * 0.75f) << 8) | (s32)((f32)comet_debris_color_red * 0.75f);
    defaults.c[2] = ((s32)((f32)comet_debris_color_alpha * 0.5f) << 24) | ((s32)((f32)comet_debris_color_blue * 0.5f) << 16) | ((s32)((f32)comet_debris_color_green * 0.5f) << 8) | (s32)((f32)comet_debris_color_red * 0.5f);
    part = (f32)comet_debris_color_alpha * 0.25f;
    part2 = (f32)comet_debris_color_blue * 0.25f;
    defaults.c[3] = ((s32)part << 24) | ((s32)part2 << 16) | ((s32)((f32)comet_debris_color_green * 0.25f) << 8) | (s32)((f32)comet_debris_color_red * 0.25f);
    shades = defaults;
    low = 0;
    cheap = 0;
    if (rand_below(3) != 0 && D_00222B8C < 0.8f) {
        low = 1;
        cheap = 2;
    }
    debris = debris_particle_spawn(&vars->position, &velocity, rand_int(120, 150), cheap, low, 0x80404850, &shades, 0, 50, 120, 1.0f, 14.6f);
    if (debris != 0) {
        f32 factor = rand_range(D_00221220, D_00221224);
        debris->speed = debris->shape->speed * factor;
    }
}
