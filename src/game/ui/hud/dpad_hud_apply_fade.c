#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 dpad_hud_widgets;
extern u8 dpad_hud_states[];
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern void gui_element_get_position(s32, void *, f32 *);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);

/* Applies the panel's fade times visibility as its opacity and slides it vertically with that
   value. */
void dpad_hud_apply_fade(void)
{
    f32 *state = (f32 *)(dpad_hud_states + gui_context_current() * 0x64);
    f32 opacity = state[1] * state[2];
    f32 position[2];

    gui_element_set_alpha(dpad_hud_widgets, opacity);
    gui_element_get_position(dpad_hud_widgets, &position[0], &position[1]);
    gui_element_set_position(dpad_hud_widgets, position[0], (1.0f - opacity) * 0.2f + 0.5f);
}
