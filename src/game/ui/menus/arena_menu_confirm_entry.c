#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 text_get(s32);
extern void ui_play_sound(s32 arg0);
extern void ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void arena_menu_accept(void);
extern s32 gui_context_current(void);
extern void *challenge_def_get(s32 arg0);
extern s32 challenge_id_get(s32 arg0, s32 arg1);
extern s32 challenge_set_level_get(s32 arg0);
extern void arena_menu_prompt_callback(s32);
extern s32 current_level;
extern s32 current_challenge_index;
extern s32 challenge_menu_level;
extern u8 arena_menus[];

/* Validates the current player's selected entry and shows a message dialog. */
void arena_menu_confirm_entry(void)
{
    s32 player;
    u8 *list;
    u8 *entry;
    u8 *item;
    s32 selected;
    s32 differs;
    s32 text_id;
    s32 record;

    player = gui_context_current();
    list = arena_menus + player * 0x534;
    list += 0x4C8;
    if (*(s32 *)(list + 0x50) > 0) {
        selected = *(s32 *)(list + 0x54);
        entry = 0;
        if (selected >= 0) {
            entry = *(u8 **)(list + 0x34) + selected * 0x18;
        }
        item = *(u8 **)(entry + 8);
        if (*item == 0) {
            record = challenge_set_level_get(challenge_menu_level);
            record = challenge_id_get(record, *(s32 *)(item + 4));
            entry = challenge_def_get(record);
            differs = current_challenge_index != *(s32 *)(item + 4);
            if (challenge_set_level_get(*(s32 *)entry) != current_level % 20) {
                ui_play_sound(7);
                text_id = 0x3056;
            } else if (differs) {
                if (current_challenge_index == -1) {
                    arena_menu_accept();
                    return;
                }
                ui_play_sound(7);
                text_id = 0x3057;
            } else {
                ui_play_sound(7);
                text_id = 0x305B;
            }
            ui_message_box_open(player, (const char *)text_get(text_id), arena_menu_prompt_callback, 3, 0, 0, 0, -1.0f);
        } else {
            ui_play_sound(4);
        }
    }
}
