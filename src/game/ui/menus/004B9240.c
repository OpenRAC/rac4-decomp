#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 D_002217B8;
extern s32 controls_page;
extern s32 D_001CDAA0;
extern s32 gui_context_current(void);
extern void func_004B96A8(void);
extern void func_004B9440(void);
extern s32 func_00499CA0(s32, s32);
extern s32 ui_id_offset(const s32 *, s32);
extern void gui_element_set_image_index(s32, s32);
extern void func_00506120(s32, s32);
extern void func_0049D308(s32, s32, s32);
extern void func_0049D170(s32, s32, s32);
extern void func_0049D280(s32, s32);
extern void func_0049C290(s32, s32);

/* Builds the controls page for the current player, sets its state to 1, loads its image and sets
   up the page's selector and buttons. */
void func_004B9240(void) {
    s32 player = gui_context_current();
    s32 *record = (s32 *)((player << 4) + (s32)&D_002217B8);
    func_004B96A8();
    func_004B9440();
    record[0] = 1;
    record[3] = func_00499CA0((s32)&D_001CDAA0, -1);
    gui_element_set_image_index(ui_id_offset(&controls_page, 1), 1);
    func_00506120(ui_id_offset(&controls_page, 1), record[3]);
    func_0049D308(player, 0, controls_page);
    func_0049D170(player, 0, ui_id_offset(&controls_page, 1));
    func_0049D280(player, 1);
    func_0049C290(player, 0);
}
