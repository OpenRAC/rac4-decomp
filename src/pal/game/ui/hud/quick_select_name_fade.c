/* cflags: @divpad -ffast-math */
#include "common.h"
#include "pal/menu_context.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 kind;
    u8 pad4[0x64];
    f32 timer;
    u8 pad6C[0x4C];
} State;

extern State quick_select_pal[];
extern s32 quick_select_widgets_pal;
extern s32 gui_element_set_alpha(u32 handle, f32 amount);

/* Decay the timer for the active page and update its progress display. */
void quick_select_name_fade(void)
{
    State *state = &quick_select_pal[gui_context_current()];

    if (state->timer > 0.0f && state->kind == 2) {
        f32 remaining = state->timer - 0.033f;
        f32 duration = 5.0f;
        f32 unit;

        remaining = remaining > 0.0f ? remaining : 0.0f;
        state->timer = remaining;
        unit = remaining / duration;
        unit = unit < 1.0f ? unit : 1.0f;
        gui_element_set_alpha(ui_id_offset(&quick_select_widgets_pal, 0x2F), unit);
    }
}
