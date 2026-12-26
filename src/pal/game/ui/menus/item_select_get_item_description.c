#include "pal/category_record.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

s32 is_online_game = 0;
extern s32 D_0021EE58;
extern s32 gui_context_current(void);
extern const char *item_select_setting_text(void);
extern s32 item_select_get_slot_item(s32);
extern s32 item_select_get_split_screen_weapon(s32);
extern const char *text_get(s32);
const char *item_select_get_item_description(s32 index)
{
    PalCategoryRequest event;
    PalCategoryRecord *state = (PalCategoryRecord *)((u32)item_select_screens + (u32)gui_context_current() * 0x64);
    s32 text;
    s32 selection;
    if (index == 8) {
        event.type = 5;
        event.selection = state->selection;
        mission_rewards_copy(&event);
        text = event.description;
        goto display;
    }
    if (index == 9)
        return item_select_setting_text();
    if (is_online_game != 0 || D_0021EE58 != 1) {
        if (index < 8) {
            text = ((PalCategoryResource *)squad_item_get_def(item_select_get_slot_item(index)))->text_id;
            goto display;
        }
        selection = item_select_get_slot_item(index);
    } else
        selection = item_select_get_split_screen_weapon(index);
    text = ((PalCategoryDescriptor *)weapon_def_get(selection, 0))->text_id;
display:
    return text_get(text);
}
