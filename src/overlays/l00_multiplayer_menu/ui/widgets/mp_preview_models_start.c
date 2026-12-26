/* cflags: -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_preview_model_classes[];
extern s32 mp_preview_model_count;
extern s32 mp_preview_model_random_frames[];

s32 rand_below(s32);
void hud_moby_delete_all(void);
void hud_moby_set_window(s32, s32, s32, s32);
void mp_preview_model_set(s32, s32, s32, f32, f32, f32);

/* Empties the four preview model slots, sets the HUD model window and places the first model. */
void mp_preview_models_start(s32 model_class, s32 value, f32 y, f32 z, f32 x, s32 window_x, s32 window_y, s32 window_w, s32 window_h) {
    s32 i;
    mp_preview_model_count = 0;
    for (i = 0; i < 4; i++) {
        mp_preview_model_classes[i] = -1;
        mp_preview_model_random_frames[i] = rand_below(0x28);
    }
    hud_moby_delete_all();
    hud_moby_set_window(window_x, window_y, window_w, window_h);
    mp_preview_model_set(0, model_class, value, y, z, x);
}
