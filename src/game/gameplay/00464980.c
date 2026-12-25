/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

void func_001633C0(s32 value);
void fill_words(void *destination, s32 value, s32 bytes);
void func_00453630(void *destination, s32 bytes);
void anim_layer_pool_clear(void);
s64 func_0046F6F8(void);
s32 timestep_set_mode(s32 value);

extern s32 D_00171D38[];
extern f32 frame_time_scale;
extern s32 is_online_game;
extern s32 view_matrices[];
extern u8 moby_grid[];
extern u8 D_002640E0[];
extern s32 hero_list[];

typedef struct {
    u8 unknown[0x10];
    s32 field_10;
    s32 field_14;
} StateView;
extern StateView D_00239740;

/* Resets per-level state: clears several work areas, seeds the random generator with 1234 when
   `is_online_game` is not 1, applies the display setting and flushes the cache over two buffers. */
void func_00464980(void)
{
    fill_words(hero_list, 0, sizeof(s32));
    fill_words(view_matrices, 0, 0x1D0);
    anim_layer_pool_clear();
    func_0046F6F8();
    if (is_online_game != 1) {
        func_001633C0(0x4D2);
    }
    if (D_00171D38[0]) {
        if (frame_time_scale == 1.0f) {
            timestep_set_mode(1);
        }
    } else if (frame_time_scale != 1.0f) {
        timestep_set_mode(0);
    }
    D_00239740.field_10 = 0;
    D_00239740.field_14 = 0;
    func_00453630(moby_grid, 0x1C000);
    func_00453630(D_002640E0, 0xC0);
}
