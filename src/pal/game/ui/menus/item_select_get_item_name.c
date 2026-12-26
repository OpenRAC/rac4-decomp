#include "pal/category_record.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 gui_context_current(void);
extern const char *func_004CCB18(void);
extern s32 item_select_get_slot_item(s32);
extern s32 item_select_get_split_screen_weapon(s32);
extern const char *text_get(s32);

const char *item_select_get_item_name(s32 a0)
{
    PalCategoryRecord *record = &item_select_screens[gui_context_current()];
    s32 id;

    if (a0 == 8) {
        s32 table[6] = {0x32A8, 0x32A9, 0x32AA, 0x32AB, 0x32AC, 0x32AC};
        id = table[record->selection];
        goto done;
    }
    if (a0 == 9) {
        return func_004CCB18();
    }
    if (is_online_game == 0 && D_0021EE58 == 1) {
        goto special;
    }
    if (a0 < 8) {
        id = ((PalCategoryResource *)squad_item_get_def(item_select_get_slot_item(a0)))->title_id;
        goto done;
    }
    id = ((PalCategoryDescriptor *)weapon_def_get(item_select_get_slot_item(a0), 0))->title_id;
    goto done;

special:
    id = ((PalCategoryDescriptor *)weapon_def_get(item_select_get_split_screen_weapon(a0), 0))->title_id;
done:
    return text_get(id);
}
