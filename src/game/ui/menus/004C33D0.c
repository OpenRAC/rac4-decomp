#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct E_004C33D0 {
    u8 pad0[0x18];
    s32 alpha_cursor;
    u8 pad1C[0x58 - 0x1C];
    s8 slot_mods[10];
    u8 pad62[0x74 - 0x62];
} E_004C33D0;

typedef struct T_004C33D0 {
    s32 unk0;
    s32 unk4;
} T_004C33D0;

extern E_004C33D0 weapon_mod_menus[];
extern s32 D_00221888;
extern T_004C33D0 D_003D22E0[];
extern s32 D_003D2320[];
extern T_004C33D0 D_003D2248[];
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_context_current(void);

/* Gives the current alpha mod's widgets, and every weapon mod slot holding that mod, the normal
   color. */
void func_004C33D0(void) {
    E_004C33D0 *menu;
    s32 i;

    menu = &weapon_mod_menus[gui_context_current()];
    gui_element_set_color(ui_id_offset(&D_00221888, D_003D22E0[menu->alpha_cursor].unk0), 0x80808080);
    gui_element_set_color(ui_id_offset(&D_00221888, D_003D2320[menu->alpha_cursor]), 0x80808080);
    for (i = 0; i < 10; i++) {
        if (menu->slot_mods[i] == menu->alpha_cursor + 1) {
            gui_element_set_color(ui_id_offset(&D_00221888, D_003D2248[i].unk0), 0x80808080);
        }
    }
}
