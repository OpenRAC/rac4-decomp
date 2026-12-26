/* cflags: -mno-split-addresses */
#include "pal/l00_menu_layout.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 mp_preview_model_count;
extern s32 mp_preview_model_classes[4];
extern void *mp_preview_model_random_frames_l00[4];
extern void *rand_below(s32);
extern void hud_moby_delete_all(void);
extern void hud_moby_set_window(s32, s32, s32, s32);
extern void mp_preview_model_set(s32, s32, s32, f32, f32, f32);

/* Empties the four preview model slots, sets the HUD model window and places the first model. */
void mp_preview_models_start(f32 x, f32 y, f32 z, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f)
{
    s32 i;
    mp_preview_model_count = 0;
    for (i = 0; i < 4; i++) {
        mp_preview_model_classes[i] = -1;
        mp_preview_model_random_frames_l00[i] = rand_below(40);
    }
    hud_moby_delete_all();
    hud_moby_set_window(c, d, e, f);
    mp_preview_model_set(0, a, b, x, y, z);
}
