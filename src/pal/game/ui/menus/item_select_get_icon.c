#include "pal/category_record.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 gui_context_current(void);
extern s32 item_select_get_level_icon(void);
extern s32 item_select_get_slot_item(s32), item_select_get_split_screen_weapon(s32);
extern s32 is_online_game, D_0021EE58;

s32 item_select_get_icon(s32 selection)
{
    PalCategoryRequest request;
    PalCategoryRecord *state = (PalCategoryRecord *)((u32)item_select_screens + (u32)gui_context_current() * 0x64);
    if (selection == 8) {
        request.type = 5;
        request.selection = state->selection;
        mission_rewards_copy(&request);
        return request.value;
    }
    if (selection == 9)
        return item_select_get_level_icon();
    if ((is_online_game || D_0021EE58 != 1) && selection < 8)
        return ((PalCategoryResource *)squad_item_get_def(item_select_get_slot_item(selection)))->text;
    return ((PalCategoryDescriptor *)weapon_def_get(item_select_get_split_screen_weapon(selection), 0))->text;
}
