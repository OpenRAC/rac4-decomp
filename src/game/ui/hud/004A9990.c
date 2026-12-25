#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad[0x2C];
    char name[0x30];
    char s5C[6];
    char s62[0x56];
} Type1;
extern Type1 quick_select[];
extern s32 D_00221650;
extern char D_0021F6E8[];
extern s32 func_00497810(u32 index);
extern u32 func_004989C0(s32 a0, s32 a1);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_color(u32, u32);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_element_set_corner_colors(s32 handle, s32 a, s32 b, s32 c, s32 d);
extern s32 gui_context_current(void);
extern s32 func_00505B70(s32 index, s32 handle);

/* Builds the quick select widgets for the screen layout: title, ammo texts, upgrade bar and nine
   entries, registered as UI root 0xB. */
void func_004A9990(void)
{
    s32 player = gui_context_current();
    Type1 *menu = (Type1 *)((u32)player * 0xB8 + (u32)quick_select);
    s32 a;
    s32 b;
    s32 i;
    s32 j;

    switch (func_00497810(player)) {
    case 0:
    case 1:
    case 2:
    case 3:
        func_00501638(&D_00221650, 0xF, -1);
        break;
    case 4:
        func_00501638(&D_00221650, 0x10, -1);
        break;
    }
    func_00505B70(0xB, D_00221650);
    gui_element_set_text(ui_id_offset(&D_00221650, 0x23), menu->name);
    gui_element_set_text(ui_id_offset(&D_00221650, 0x30), menu->s5C);
    gui_element_set_text(ui_id_offset(&D_00221650, 0x32), menu->s62);
    gui_element_set_text(ui_id_offset(&D_00221650, 0x31), D_0021F6E8);
    a = func_004989C0(player, 0);
    b = func_004989C0(player, 2);
    gui_element_set_corner_colors(ui_id_offset(&D_00221650, 0x2E), b, a, b, a);
    gui_element_set_shadow(ui_id_offset(&D_00221650, 0x33), 1);
    for (i = 0; i < 9; i++) {
        gui_element_set_shadow(ui_id_offset(&D_00221650, i + 0xF), 1);
        gui_element_set_alpha(ui_id_offset(&D_00221650, i + 6), 0.0f);
        gui_element_set_color(ui_id_offset(&D_00221650, i + 6), a);
    }
    for (j = 0; j < 2; j++) {
        gui_element_set_shadow(ui_id_offset(&D_00221650, j + 0x26), 1);
    }
    gui_element_set_alpha(ui_id_offset(&D_00221650, 1), 0.0f);
    gui_element_set_alpha(ui_id_offset(&D_00221650, 0x24), 1.0f);
}
