#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 state;
    f32 fade;
    u8 unknown8[0x48];
} State;

extern State hud_counter_states[];
extern s32 gui_context_current_pal(void);
extern s32 func_0049B418(f32 *, f32);
extern void hud_counter_apply_fade(void);
extern void hud_multiplier_update(void);
extern void hud_counter_update_total(void);
extern void gui_id_base_clear(void *);

/* Updates the counter HUD for a frame: fades it in or out, then animates and draws it; closes
   the screen once faded out. */
void hud_counter_update(void *object)
{
    State *state = &hud_counter_states[gui_context_current_pal()];

    switch (state->state) {
    case 0:
        if (!(u8)func_0049B418(&state->fade, 1.0f)) {
            state->state = 1;
        }
        hud_counter_apply_fade();
        break;
    case 1:
        break;
    case 2:
        if (!(u8)func_0049B418(&state->fade, 0.0f)) {
            gui_id_base_clear(object);
        }
        hud_counter_apply_fade();
        break;
    }
    hud_multiplier_update();
    hud_counter_update_total();
}
