#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct State {
    s32 unk, mode;
    f32 start, current;
    u8 pad10[8];
    u32 value;
    u32 pad1C;
    f32 target;
    u8 selected, pending;
    u8 pad26[10];
    f32 active;
    s32 extra;
} State;
extern State meter_overlay_state;
extern s32 D_00221758;
extern void func_004B5390(void), meter_overlay_draw(void), func_004B5250(void);
extern s32 ui_id_offset(s32 *, s32), gui_element_set_image_index(s32, u32);
/* Creates the meter overlay, snaps the shown value to the real one, sets its icon and draws it,
   then starts fading in or appears at once. */
void func_004B4E48(void)
{
    func_004B5390();
    {
        State *state = &meter_overlay_state;
        s32 *layout = &D_00221758;
        state->active = 0;
        state->current = state->start;
        state->target = (f32)state->selected;
        gui_element_set_image_index(ui_id_offset(layout, 6), state->value);
        meter_overlay_draw();
        func_004B5250();
        if (state->pending)
            state->mode = 2;
        else
            state->mode = 1;
    }
}
