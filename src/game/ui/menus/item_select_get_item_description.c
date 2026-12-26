#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern void *squad_item_get_def(u32 index);
extern void mission_rewards_copy(void *arg0);
extern const char *item_select_setting_text(void);
extern s32 item_select_get_slot_item(s32);
extern s32 item_select_get_split_screen_weapon(s32 i);
extern s32 gui_context_current(void);
extern void *weapon_def_get(s32 arg0, s32 arg1);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern char item_select_screens[];

/* Look up the text id for a slot and resolve it. */
s32 item_select_get_item_description(s32 arg0)
{
    s32 buf[8];
    char *p = item_select_screens + gui_context_current() * 100;
    s32 id;
    s32 idx;

    if (arg0 == 8) {
        buf[0] = 5;
        buf[1] = *(s32 *)(p + 0x38);
        mission_rewards_copy(buf);
        id = buf[5];
    } else if (arg0 == 9) {
        return (s32)item_select_setting_text();
    } else {
        if (is_online_game != 0 || D_0021EDD8 != 1) {
            if (arg0 < 8) {
                id = *(s16 *)((char *)squad_item_get_def(item_select_get_slot_item(arg0)) + 2);
                goto done;
            }
            idx = item_select_get_slot_item(arg0);
        } else {
            idx = item_select_get_split_screen_weapon(arg0);
        }
        id = *(s16 *)((char *)weapon_def_get(idx, 0) + 8);
    }
done:
    return text_get(id);
}
