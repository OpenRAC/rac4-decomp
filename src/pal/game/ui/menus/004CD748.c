#include "pal/category_record.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 gui_context_current(void);
extern s32 func_004CC978(void);
extern s32 item_select_get_slot_item(s32), func_004CCFD8(s32);
extern s32 is_online_game, D_0021EE58;

s32 func_004CD748(s32 selection)
{
    PalCategoryRequest request;
    PalCategoryRecord *state = (PalCategoryRecord *)((u32)item_select_screens + (u32)gui_context_current() * 0x64);
    if (selection == 8) {
        request.type = 5;
        request.selection = state->selection;
        func_00498C98(&request);
        return request.value;
    }
    if (selection == 9)
        return func_004CC978();
    if ((is_online_game || D_0021EE58 != 1) && selection < 8)
        return ((PalCategoryResource *)squad_item_get_def(item_select_get_slot_item(selection)))->text;
    return ((PalCategoryDescriptor *)weapon_def_get(func_004CCFD8(selection), 0))->text;
}
