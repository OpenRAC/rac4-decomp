#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_full_screen_message_box_short[];
extern u8 ui_player_message_boxes_short[];
extern s32 ui_take_menu_button(s32);
extern void sound_update(void);
extern void ui_message_box_unhighlight_button(s32, s32);
extern void ui_message_box_highlight_button(s32, s32);
extern void ui_message_box_confirm(s32);
extern void index_step_previous(s32 *, s32, s32);
extern void index_step_next(s32 *, s32, s32);
extern void ui_play_sound(s32);

/* Handles a menu button for a message box: moves the selection between buttons or confirms or
   cancels, depending on which exits the box allows. */
void ui_message_box_handle_input(s32 context) {
    u8 *box;

    if (context == 4) box = ui_full_screen_message_box_short;
    else box = ui_player_message_boxes_short + (context << 9);

    switch (ui_take_menu_button(4)) {
    case 6:
    case 8:
        sound_update();
        sound_update();
        ui_message_box_unhighlight_button(context, *(s32 *)(box + 0x14));
        index_step_previous((s32 *)(box + 0x14), *(s32 *)(box + 0x10), 0);
        ui_play_sound(0);
        ui_message_box_highlight_button(context, *(s32 *)(box + 0x14));
        break;
    case 5:
    case 7:
        sound_update();
        sound_update();
        ui_message_box_unhighlight_button(context, *(s32 *)(box + 0x14));
        index_step_next((s32 *)(box + 0x14), *(s32 *)(box + 0x10), 0);
        ui_play_sound(0);
        ui_message_box_highlight_button(context, *(s32 *)(box + 0x14));
        break;
    case 2:
        *(s32 *)(box + 0x14) = 0;
        ui_message_box_confirm(context);
        break;
    case 1:
        if (box[0x30] == 0) ui_message_box_confirm(context);
        break;
    case 3:
        if (box[0x30] != 0) ui_message_box_confirm(context);
        break;
    case 4:
        break;
    }
}
