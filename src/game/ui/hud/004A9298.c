#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 func_004989F0(s32 kind);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_004A86E0(void);
extern void func_004A8B10(s32 slot, s32 kind);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_color(s32, s32);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 func_0054A7E0(void *, s32);
extern s32 recent_weapons[][3];
extern s32 D_00221650;

// Updates the three slot widgets of the current player from its loadout entries.
void func_004A9298(void)
{
    s32 index = gui_context_current();
    u8 *obj = local_hero_get(index);
    s32 kind = func_004A86E0();
    s32 n = func_0054A7E0(*(void **)(obj + 0x26E4), kind);

    s32 i;

    func_004A8B10(ui_id_offset(&D_00221650, 0x33), kind);
    gui_element_set_visible(ui_id_offset(&D_00221650, 0x34), n > 0);
    gui_element_set_color(ui_id_offset(&D_00221650, 0x34), func_004989F0(n));

    for (i = 1; i < 3; i++) {
        s32 id = i + 0x27;
        func_004A8B10(ui_id_offset(&D_00221650, i + 0x25), recent_weapons[index][i]);
        n = func_0054A7E0(*(void **)(obj + 0x26E4), recent_weapons[index][i]);
        gui_element_set_visible(ui_id_offset(&D_00221650, id), n > 0);
        gui_element_set_color(ui_id_offset(&D_00221650, id), func_004989F0(n));
    }
}
