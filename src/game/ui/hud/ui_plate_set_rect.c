#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_full_screen_plates_short[];
extern u8 ui_player_plates_short[];
extern void ui_rect_anim_set_target(void *p, s32 deltas, f32 a, f32 b, f32 c, f32 d);
extern s32 gui_context_select(s32 a);
extern s32 gui_context_current(void);

/* Gives a plate a new rectangle, animating it if the plate is visible. */
void ui_plate_set_rect(s32 context, s32 plate_index, f32 x, f32 y, f32 width, f32 height)
{
    s32 saved;
    u8 *plate;
    s32 visible;

    saved = gui_context_current();
    gui_context_select(context);
    if (context == 4) {
        plate = &ui_full_screen_plates_short[plate_index * 0x30];
    } else {
        s32 row = plate_index * 0x30;
        u8 *base = ui_player_plates_short + (context << 9);
        plate = base + row;
    }
    visible = 0;
    if (plate[0x24] != 0 || *(f32 *)(plate + 0x28) != 0.0f) {
        visible = 1;
    }
    ui_rect_anim_set_target(plate, visible, x, y, width, height);
    gui_context_select(saved);
}
