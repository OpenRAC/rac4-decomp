#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct State {
    u8 prefix[0x1C];
    f32 offset;
    u8 middle[0x14];
    s32 mode;
} State;
extern State meter_overlay_state;
extern s32 meter_overlay_widgets;
extern s32 ui_player_get_layout(u32 index);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern s32 gui_set_page_root(s32 index, s32 handle);

/* Instantiates the meter layout variant that matches the screen layout, sets its offset and
   mode, and stores it in context slot 10. */
void meter_overlay_create(void)
{
    switch (ui_player_get_layout(0)) {
    case 0:
    case 2:
        gui_layout_instantiate(&meter_overlay_widgets, 0x11, -1);
        meter_overlay_state.mode = 2;
        meter_overlay_state.offset = 0.1f;
        break;
    case 1:
    case 3:
    case 4:
        gui_layout_instantiate(&meter_overlay_widgets, 0x12, -1);
        meter_overlay_state.offset = -0.4f;
        meter_overlay_state.mode = 0;
        break;
    }
    gui_set_page_root(10, meter_overlay_widgets);
}
