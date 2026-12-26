#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 *weapon_current_slot(s32);
extern s32 gui_context_current(void);

extern s32 quick_select[];
extern s32 quick_select_sector_slots[];
extern s32 quick_select_page_items[];

// Resolve the current character's slot value: look up the entry table by index,
// fall back to `weapon_current_slot` for kinds 4 and 2, otherwise read the value out of
// the 3D1738 / 3D17A0 tables.
s32 quick_select_get_highlighted_weapon(void) {
    s32 index = gui_context_current();
    s32 *entry = (s32 *)((u8 *)quick_select + index * 0xB8);
    s32 kind = entry[0x20];
    if (kind == 4 || entry[0] == 2) {
        return *weapon_current_slot(index);
    }
    return *(s32 *)((u8 *)quick_select_page_items + (*(s32 *)((u8 *)quick_select_sector_slots + kind * 4) * 4) + (entry[0x23] << 5));
}
