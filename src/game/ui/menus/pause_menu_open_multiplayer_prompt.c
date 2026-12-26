#include "common.h"
#include "names/game.h"

// Register the menu callback for the current owner and resource id.
extern s32 text_get(s32);
extern void ui_play_sound(s32);
extern void ui_message_box_open(s32, s32, void (*)(void *), s32, f32, s32, s32, s32);
extern s32 gui_context_current(void);
extern void pause_menu_multiplayer_prompt_callback(void *);
/* Plays menu sound 11 and opens a three-button message box with text 0x2F27 for the current
   player, with `pause_menu_multiplayer_prompt_callback` as its callback. */
void pause_menu_open_multiplayer_prompt(void) {
    s32 player;
    ui_play_sound(0xB);
    player = gui_context_current();
    ui_message_box_open(player, text_get(0x2F27), pause_menu_multiplayer_prompt_callback, 3, -1.0f, 0, 0, 0);
}
