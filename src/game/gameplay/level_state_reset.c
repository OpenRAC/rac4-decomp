/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

void random_seed_set(s32 value);
void fill_words(void *destination, s32 value, s32 bytes);
void mem_clear_quadword_pairs(void *destination, s32 bytes);
void anim_layer_pool_clear(void);
s64 joint_pool_init(void);
s32 timestep_set_mode(s32 value);

extern s32 game_settings[];
extern f32 frame_time_scale;
extern s32 is_online_game;
extern s32 view_matrices[];
extern u8 moby_grid[];
extern u8 moby_grid_block_bitmap[];
extern s32 hero_list[];

typedef struct {
    u8 unknown[0x10];
    s32 field_10;
    s32 field_14;
} CollisionHit;
extern CollisionHit coll_hit;

/* Resets per-level state: clears several work areas, seeds the random generator with 1234 when
   `is_online_game` is not 1, applies the display setting and flushes the cache over two buffers. */
void level_state_reset(void)
{
    fill_words(hero_list, 0, sizeof(s32));
    fill_words(view_matrices, 0, 0x1D0);
    anim_layer_pool_clear();
    joint_pool_init();
    if (is_online_game != 1) {
        random_seed_set(0x4D2);
    }
    if (game_settings[0]) {
        if (frame_time_scale == 1.0f) {
            timestep_set_mode(1);
        }
    } else if (frame_time_scale != 1.0f) {
        timestep_set_mode(0);
    }
    coll_hit.field_10 = 0;
    coll_hit.field_14 = 0;
    mem_clear_quadword_pairs(moby_grid, 0x1C000);
    mem_clear_quadword_pairs(moby_grid_block_bitmap, 0xC0);
}
