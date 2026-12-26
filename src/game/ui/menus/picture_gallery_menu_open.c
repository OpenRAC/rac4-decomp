/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 picture_gallery_menu_get_screen(s32);
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);

/* Opens the 34-entry picture screen under the given player's menu context and plays a sound. */
void picture_gallery_menu_open(s32 player) {
    s32 temp_s1;

    temp_s1 = gui_context_current();
    gui_context_select(player);
    gui_id_base_reset(picture_gallery_menu_get_screen(player));
    gui_queue_screen(picture_gallery_menu_get_screen(player));
    gui_context_select(temp_s1);
    ui_play_sound(0xB);
}
