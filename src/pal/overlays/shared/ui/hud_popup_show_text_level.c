#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x1C];
    s32 timer;
    s32 f20;
    u32 flags;
} HudPopupScreenState;

extern HudPopupScreenState hud_popup_screen_state;
extern s32 is_multiplayer;
extern s32 is_offline_arena_level;

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32 a);
extern s32 gui_element_set_text_level(s32 handle, u32 value);
extern s32 gui_element_get_text_size_level(s32 handle, float *a, float *b);
extern s32 gui_element_set_y_level(u32 id, f32 value);
extern s32 gui_element_set_size_level(s32 handle, f32 a, f32 b);
extern void ui_plate_set_rect_from_element_level(s32 param_a, s32 param_b, s32 source);

/* Under context 4, sets bit 2 and timer f1C of `hud_popup_screen_state` (300 when time < 0), sets handle 0xE0002 to value and places it; restores the context. */
void hud_popup_show_text_level(u32 value, s32 time) {
    s32 saved;
    f32 x;
    f32 y;

    saved = gui_context_current();
    gui_context_select(4);
    hud_popup_screen_state.flags |= 2;
    if (time < 0) {
        time = 300;
    }
    hud_popup_screen_state.timer = time;
    gui_element_set_text_level(0xE0002, value);
    x = 0.0f;
    y = 0.0f;
    gui_element_get_text_size_level(0xE0002, &x, &y);
    if (is_multiplayer == 0 && is_offline_arena_level == 1) {
        gui_element_set_y_level(0xE0002, 0.5f);
    } else {
        gui_element_set_y_level(0xE0002, 0.95f - y * 0.5f);
    }
    gui_element_set_size_level(0xE0002, 0.40625f, y);
    if (hud_popup_screen_state.f20 != 0) {
        ui_plate_set_rect_from_element_level(4, 0, 0xE0002);
    }
    gui_context_select(saved);
}
