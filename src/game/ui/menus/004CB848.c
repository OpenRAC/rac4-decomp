#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    s32 state;
    s32 selected;
    s32 flags;
    u8 _pC[0x58];
} Type1;

extern void func_0049C290(s32 param, s32 count);
extern void func_0049C400(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void func_0049D170(s32 param_a, s32 param_b, s32 source);
extern void func_0049D280(s32 player, s32 count);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004CB938(void);
extern void func_004CC148(s32 selection);
extern void func_004CC450(void);
extern void func_004CD008(void);
extern s32 gui_context_current(void);
extern s32 item_select_gui;
extern Type1 item_select_screens[];

/* Opens the item select screen for the current player: resets the selection, builds the widgets
   and the entries, and shows the first available one. */
void func_004CB848(void) {
    s32 id = gui_context_current();
    Type1 *e = &item_select_screens[id];
    s32 v;
    e->selected = -1;
    e->state = 1;
    func_004CC450();
    func_004CD008();
    func_004CB938();
    func_0049D170(id, 0, ui_id_offset(&item_select_gui, 0x22));
    func_0049D280(id, 1);
    v = item_select_gui;
    func_0049C400(id, 0, v, ui_id_offset(&item_select_gui, 0x22), 0);
    if (e->selected >= 0) {
        func_0049C290(id, 1);
    }
    func_004CC148(e->selected);
    e->flags = 1;
}
