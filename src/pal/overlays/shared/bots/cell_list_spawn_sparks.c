/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x[8];
    f32 y[8];
    u8 pad40[0x91 - 0x40];
    u8 count;
} Sparks;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Player;

typedef struct {
    u8 pad000[0x168];
    u8 *sprites;
} TextureTable;

extern TextureTable particle_texture_table;
extern s32 D_L00_00222390[2];
extern Player *local_hero_get_pal(s32);
extern vu0_q vector_random_in_box(f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern f32 rand_range_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern u8 *particle_spawn_falling_flame(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* The address of coordinate i of one axis: 0 for x, 1 for y. */
static __inline__ const f32 *coordinate(const Sparks *self, s32 axis, s32 i) {
    const f32 *list = axis ? self->y : self->x;
    return &list[i];
}

/* Spawns one or two fading sparks at each of the object's points, 1.5 above the first player's height.
   position is read before it is set, as on the disc: only its w is left. */
void cell_list_spawn_sparks(Sparks *self) {
    s32 i;
    f32 chance;

    if (self != NULL) {
        for (i = 0; i < self->count; i++) {
            for (chance = 1.1f; rand_range_pal(0.0f, 1.0f) < chance; chance -= 1.0f) {
                vu0_q position;
                const f32 *x;
                const f32 *y;
                Player *player;
                vu0_q offset;
                u8 *particle;
                s32 life;
                s32 color;
                s32 spin = rand_int_pal(0, 2) - 1;
                f32 size = rand_range_pal(0.25f, 1.25f) * 210000.0f;

                x = coordinate(self, 0, i);
                y = coordinate(self, 1, i);
                player = local_hero_get_pal(0);
                position = vu0_set_xyz(position, vu0_join(vu0_load_pair(*x, *y), vu0_pair_mixed(vu0_lane_z(player->position) + 1.5f, 0)));
                offset = vector_random_in_box(0.5f);
                position = vu0_add_xyz(position, offset);
                life = rand_int_pal(37, 56);
                color = color_mix_pal(0x80000080, 0x80800060, rand_range_pal(0.0f, 1.0f));
                particle = particle_spawn_falling_flame(&position, D_L00_00222390, life, color, spin, 0x75, 0, size, size * 0.1f, -0.0027200002f, 0);
                if (rand_range_pal(0.0f, 1.0f) < 0.5f) {
                    particle[3] = 0x44;
                    particle[2] = particle_texture_table.sprites[rand_below_pal(2)];
                }
            }
        }
    }
}
