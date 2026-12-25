#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 _pC[0x58];
} Type1;

extern s32 index_step_previous(s32 *, s32, s32 (*)(s32));
extern s32 func_00497628(s32 *, s32, s32 (*)(s32));
extern void func_00497980(s32 arg0);
extern s32 func_004CC0B8(s32 arg0);
extern void func_004CC100(s32 arg0);
extern void func_004CC148(s32 selection);
extern s32 gui_context_current(void);
extern Type1 item_select_screens[];

/* Steps the selected item of the current player backward or forward among the available ones (12
   entries); on a change it shows the new one, plays sound 0xF and marks dirty bit 1. */
void func_004CC2E8(s32 mode) {
    Type1 *e = &item_select_screens[gui_context_current()];
    s32 changed;

    if (e->f4 < 0) {
        return;
    }
    func_004CC100(e->f4);
    switch (mode) {
    case 0:
        e->f4--;
        changed = index_step_previous(&e->f4, 0xC, func_004CC0B8);
        break;
    case 1:
        e->f4++;
        changed = func_00497628(&e->f4, 0xC, func_004CC0B8);
        break;
    case 3:
        changed = func_00497628(&e->f4, 0xC, func_004CC0B8);
        break;
    case 2:
        changed = index_step_previous(&e->f4, 0xC, func_004CC0B8);
        break;
    default:
        changed = 0;
        break;
    }
    if (changed != 0) {
        func_004CC148(e->f4);
        func_00497980(0xF);
        e->f8 |= 1;
    }
}
