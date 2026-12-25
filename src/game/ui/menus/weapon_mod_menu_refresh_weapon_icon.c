#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 a, b, flags, selection;
    char pad[0x60];
    s32 image;
} State;
typedef struct {
    char pad[0x29];
    u8 label;
} Info;
extern State weapon_mod_menus[];
extern char D_001CD980[];
extern s32 D_00221880;
extern s32 gui_context_current(void), func_004978C0(s32), func_00499CA0(void *, s32), ui_id_offset(s32 *, s32), func_00506120(s32, s32);
extern void *local_hero_get(s32);
extern Info *weapon_def_get(s32, s32);
extern void func_00499CE0(s32);
/* Reloads the image for the selected weapon, attaches it to its widget and clears flag bit 2. */
void weapon_mod_menu_refresh_weapon_icon(void)
{
    s32 context = gui_context_current();
    State *menu;
    char *descriptor;
    local_hero_get(context);
    menu = weapon_mod_menus + context;
    descriptor = D_001CD980 + weapon_def_get(func_004978C0(menu->selection), 0)->label * 8;
    if (menu->image) {
        func_00499CE0(menu->image);
        menu->image = 0;
    }
    menu->image = func_00499CA0(descriptor, -1);
    func_00506120(ui_id_offset(&D_00221880, 0x1D), menu->image);
    menu->flags &= ~4;
}
