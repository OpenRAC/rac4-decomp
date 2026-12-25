#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct S4B8928_A {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[8];
} S4B8928_A;

typedef struct S4B8928_B {
    u8 unk0;
    u8 pad1[7];
    s32 unk8;
    s32 unkC;
    u8 pad10[4];
} S4B8928_B;

extern S4B8928_A D_0030A160[];
extern S4B8928_B D_003D9370[];
extern s32 options_menu_page;
extern s32 gui_context_current(void);
extern s32 ui_id_offset(void *, s32);
extern s32 gui_element_set_color(s32, s32);

/* Colors the two elements of the current player's selected options tab: bright when the tab is
   enabled, dimmer otherwise. */
void func_004B8928(void) {
    s32 tab = D_0030A160[gui_context_current()].unk4;
    s32 color = (D_003D9370[tab].unk0 != 0) ? 0x80808080 : 0x80404040;

    gui_element_set_color(ui_id_offset(&options_menu_page, D_003D9370[tab].unk8), color);
    gui_element_set_color(ui_id_offset(&options_menu_page, D_003D9370[tab].unkC), color);
}
