/* cflags: -G16 */
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/level_11.h"
#include "names/pal/levels.h"

typedef struct {
    PalEffectQuad position;
    PalEffectQuad f10;
    PalEffectQuad direction;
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
} TrailEffect;

extern PalEffectQuad D_00222C50;
extern TrailEffect meteor_impact_trail_template;
extern s32 sound_play_moby(s32, s32, void *);
extern PalEffectQuad gravity_get_direction(PalEffectQuad, s32);
extern f32 rand_range(f32, f32);
extern void shatter_explosion_spawn_simple(TrailEffect *, s32);

/* Emit a coloured burst at the supplied position, then start five trails there. */
void meteor_impact_burst(void *moby, PalEffectQuad *position)
{
    PalEffectQuad direction;
    TrailEffect fx;

    sound_play_moby(1, 0, moby);
    explosion_spawn(*position, 1, 25, 20, 20, 20, 35, 2, 1.5f, 0.0f, 5.0f, 6.0f,
                  0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222C50);
    direction = gravity_get_direction(*position, 1);
    fx = meteor_impact_trail_template;
    fx.f38 = rand_range(1.2f, 3.0f);
    fx.f34 = 4.0f;
    fx.f74 = 3.0f;
    fx.direction = direction;
    fx.f30 = 10.0f;
    fx.f42 = 35;
    fx.f40 = 45;
    fx.f70 = 2;
    fx.f4C = 0.45f;
    fx.f48 = 40;
    fx.f3E = 10;
    fx.f4A = 15;
    fx.f3C = 15;
    fx.f50 = 2.0f;
    fx.position = *position;
    shatter_explosion_spawn_simple(&fx, 5);
}
