#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 pad;
    f32 value;
    char rest[0x48];
} State;
extern State hud_counter_states[];
extern s32 D_00221690;
extern s32 gui_context_current(void);
extern s32 gui_element_set_alpha(s32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
/* Fades the current player's bolt counter layout (probably bolts) to the record's opacity and
   slides it horizontally as it appears. */
void hud_counter_apply_fade(void)
{
    State *counter = &hud_counter_states[gui_context_current()];
    gui_element_set_alpha(D_00221690, counter->value);
    gui_element_set_position(D_00221690, (1.0f - counter->value) * 0.3f + 0.5f, 0.5f);
}
