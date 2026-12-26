#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *particle_texture_tables[];

extern u8 *particle_alloc(s32);
extern f32 rand_range_pal(f32, f32);
extern s32 color_from_floats(f32 r, f32 g, f32 b, f32 a);
extern s32 random_next_int(void);

u8 *particle_spawn_fading_split_smoke(u128 *pos, u128 *dir, u8 kind, s32 arg3)
{
    u8 *p = particle_alloc(0x2A);
    u8 *vars;
    f32 r;

    if (p != NULL) {
        *(u128 *)(p + 0x10) = *pos;
        vars = p + 0x20;
        *(u128 *)(p + 0x20) = *dir;
        *(s32 *)(p + 4) = color_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        p[1] = 0;
        p[9] = 0x44;
        p[3] = 0x44;
        r = rand_range_pal(0.0f, 1.0f);
        *(f32 *)(vars + 0x10) = r;
        p[8] = (s32)(r * 256.0f);
        p[2] = particle_texture_tables[0][random_next_int() & 7];
        vars[0x18] = kind;
        *(s16 *)(vars + 0x14) = 0;
        *(s16 *)(vars + 0x16) = 0;
        if (kind < 5) {
            *(f32 *)(p + 0xC) = rand_range_pal(7000.0f, 10000.0f);
            *(s16 *)(p + 0xA) = 15 - random_next_int() % 12;
        } else {
            *(s16 *)(p + 0xA) = 15;
            *(f32 *)(p + 0xC) = 10000.0f;
        }
        *(s32 *)(vars + 0x1C) = arg3;
    }
    return p;
}
