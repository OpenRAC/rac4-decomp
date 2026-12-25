#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type1;

extern void func_0049C158(s32 param_a, s32 param_b, s32 source, s32 mode);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern s32 D_2217E0;
extern Type1 D_003D9528[];
extern Type1 D_30A490[];

/* Moves the selector to the current tab's element and colors the tab's two other elements
   bright. */
void func_004BA6D8(void) {
    s32 player = gui_context_current();
    s32 tab = D_30A490[player].f4;

    func_0049C158(player, 0, ui_id_offset(&D_2217E0, D_003D9528[tab].f4), 0);
    gui_element_set_color(ui_id_offset(&D_2217E0, D_003D9528[tab].f8), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&D_2217E0, D_003D9528[tab].fC), 0x80D0D0D0);
}
