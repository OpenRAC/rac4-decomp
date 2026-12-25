/* cflags: -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"

extern s32 mp_preview_model_classes[];
extern s32 mp_preview_model_count;
extern s32 D_00223268[];

s32 rand_below(s32);
void func_0046D668(void);
void func_0046D6A8(s32, s32, s32, s32);
void func_L00_00717CC8(s32, s32, s32, f32, f32, f32);

/* Empties the four preview model slots, sets the HUD model window and places the first model. */
void func_L00_00717B50(s32 model_class, s32 value, f32 y, f32 z, f32 x, s32 window_x, s32 window_y, s32 window_w, s32 window_h) {
    s32 i;
    mp_preview_model_count = 0;
    for (i = 0; i < 4; i++) {
        mp_preview_model_classes[i] = -1;
        D_00223268[i] = rand_below(0x28);
    }
    func_0046D668();
    func_0046D6A8(window_x, window_y, window_w, window_h);
    func_L00_00717CC8(0, model_class, value, y, z, x);
}
