#include "pal/menu_context.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 D_001CDB20;
extern void func_004BA598(void);
extern void func_004BA330(void);
extern s32 func_0049A9D8(s32, s32);
extern void func_00506590(s32, s32);
extern void func_005071B8(s32, s32);
extern void func_0049E040(s32, s32, s32);
extern void func_0049DEA8(s32, s32, s32);
extern void func_0049DFB8(s32, s32);
extern void func_0049CFC8(s32, s32);

/* Builds the controls page for the current player, sets its state to 1, loads its image and sets
   up the page's selector and buttons. */
void func_004BA130(void) {
    s32 player = gui_context_current();
    MenuContext *record = menu_context(player);
    func_004BA598();
    func_004BA330();
    record->mode = 1;
    record->resource = func_0049A9D8((s32)&D_001CDB20, -1);
    func_00506590(ui_id_offset(&controls_page, 1), 1);
    func_005071B8(ui_id_offset(&controls_page, 1), record->resource);
    func_0049E040(player, 0, controls_page);
    func_0049DEA8(player, 0, ui_id_offset(&controls_page, 1));
    func_0049DFB8(player, 1);
    func_0049CFC8(player, 0);
}
