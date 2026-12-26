/* cflags: -mvu0-use-vf0-vf3 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[2];
    u8 texture;
    u8 style;
} Particle;

extern vu0_q D_221280;
extern vu0_q D_L00_00222390;
extern u8 *particle_texture_table[];

extern void effect_spawn_spinning_sprites(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void effect_spawn_streak_burst(vu0_q *, vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern Particle *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Emits the smoke of one shot at a position: an optional burst, a ring, three slow puffs and, if asked, ten puffs that
 * fly in the given direction. The first argument is not used. */
void effect_spawn_impact_burst(void *unused, vu0_q position, vu0_q direction, u32 color, u32 color2, s32 burst, s32 trail, f32 scale) {
    vu0_q point;
    vu0_q velocity;
    Particle *particle;
    s32 i, j;

    if (burst != 0) {
        effect_spawn_spinning_sprites(&D_221280, &position, 0, 0, 2, 0x1E, 0x28, 3.0f, 5.5f, 5.0f, 7.5f, 0.06f, 0.12f, 20.0f);
    }
    effect_spawn_streak_burst(&D_221280, &position, &D_L00_00222390, 0, 5, 10, 15, 11.25f, 15.0f, 7.5f, 10.0f, 40.0f);
    for (i = 2; i >= 0; i--) {
        s32 kind;
        f32 spin;

        vector_random_speed_pal(&point, 0.0f, 0.25f);
        point = vu0_add_xyz(point, position);
        kind = rand_int_pal(-2, 2);
        spin = rand_range_pal(-1.4f, -2.4f);
        particle = particle_spawn_size_color_blend(&point, &D_L00_00222390, 8, kind, color, color2, 42000.0f, 84000.0f, spin, 0);
        if (particle != 0) {
            particle->texture = particle_texture_table[91][1];
            particle->style = rand_below_pal(3) != 0 ? 0x48 : 0x44;
        }
    }
    if (trail != 0) {
        f32 end = scale * 126000.01f;

        for (j = 0; j < 10; j++) {
            f32 size, spin;
            s32 life, kind;

            vector_random_speed_pal(&point, 0.0f, 0.15f);
            point = vu0_add_xyz(vu0_scale_xyz(direction, vu0_float_x(rand_range_pal(0.0f, 0.5f) * scale)), point);
            point = vu0_add_xyz(point, position);
            velocity = vu0_scale_xyz(direction, vu0_float_x(rand_range_pal(0.1f, 0.2f) * 0.020000001f));
            size = rand_range_pal(0.21000001f, 0.36f) * 210000.0f * scale;
            life = (rand_int_pal(0x14, 0x1E) * 5 + 2) / 6;
            spin = rand_range_pal(-4.9f, -8.400001f);
            kind = rand_int_pal(-2, 2);
            particle = particle_spawn_size_color_blend(&point, &velocity, life, kind, 0x7F404040, 0, size, end, spin, 0);
            if (particle != 0) {
                particle->texture = particle_texture_table[4][0];
                particle->style = rand_below_pal(3) != 0 ? 0x48 : 0x44;
            }
        }
    }
}
