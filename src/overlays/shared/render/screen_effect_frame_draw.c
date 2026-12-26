#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct { u8 pad[0xE]; s16 a; u8 pad2[0x30]; u8 fade_alpha; } ScreenEffectState;
extern void screen_copy_buffer_draw(s32);
extern void screen_fill_color(s32, s32, s32, s32);
extern void view_draw_frame(s32);
extern s32 frame_draw_layer_mask;
extern ScreenEffectState screen_effect_state;
/* Draws a full-screen black fill, then the screen effect picked from the record at `screen_effect_state`,
   and a fade using its alpha byte when that is nonzero. */
void screen_effect_frame_draw(void) {
    screen_copy_buffer_draw(0);
    screen_fill_color(0, 0, 0, 0x80);
    if (screen_effect_state.a != 0) {
        frame_draw_layer_mask = 0x100FF;
    } else {
        frame_draw_layer_mask = 0x70;
    }
    view_draw_frame(0);
    if (screen_effect_state.fade_alpha != 0) {
        screen_fill_color(0, 0, 0, screen_effect_state.fade_alpha);
    }
}
