/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 flags;
    u8 pad04[0xE0];
    s32 fE4;
    s32 fE8;
} Type1;

extern s32 gui_context_current(void);
extern s32 func_00497768(s32 *pending, s32 *level, s32 max_level);
extern void ui_plate_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern f32 math_unlerp_clamped(f32 value, f32 lower, f32 upper);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern void ui_plate_show(s32 mode, s32 index);
extern void ui_plate_hide(s32 player, s32 index);

extern s32 is_online_game;
extern Type1 D_307B58[];

/* In mode 1, advances the player's prompt meter toward 25 steps, sizing widget 0xE000C by its
   progress and clearing flag 0x10 when it finishes. */
void hud_popup_prompt_update(void) {
    s32 id;
    s32 result;
    f32 amount;

    if (is_online_game == 1) {
        id = gui_context_current();
        result = func_00497768(&D_307B58[id].fE4, &D_307B58[id].fE8, 25);
        if (result == 1) {
            ui_plate_set_rect_from_element(id, 0, 0xE000C);
        }
        amount = (f32)D_307B58[id].fE8 / 25.0f;
        gui_element_set_alpha(0xE000C, math_unlerp_clamped(amount, 0.8f, 1.0f));
        if (amount > 0.0f) {
            ui_plate_show(id, 0);
        } else {
            ui_plate_hide(id, 0);
        }
        if (result == 2) {
            D_307B58[id].flags &= ~0x10;
        }
    }
}
