#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    s32 mode, selection, flags;
    char rest[0x58];
} State;
extern State item_select_screens[];
extern s32 func_00506BB8(void), index_step_previous(s32 *, s32, s32 (*)(s32)), func_00498280(s32 *, s32, s32 (*)(s32)), func_004CCF58(s32);
extern void func_004CCFA0(s32), func_004CCFE8(s32), func_004985F0(s32);
/* Steps the selected item of the current player backward or forward among the available ones (12
   entries); on a change it shows the new one, plays sound 0xF and marks dirty bit 1. */
void func_004CD188(s32 mode)
{
    State *p = item_select_screens + func_00506BB8();
    if (p->selection >= 0) {
        s32 found;
        func_004CCFA0(p->selection);
        switch (mode) {
        case 0:
            p->selection--;
            found = index_step_previous(&p->selection, 12, func_004CCF58);
            break;
        case 1:
            p->selection++;
            found = func_00498280(&p->selection, 12, func_004CCF58);
            break;
        case 3:
            found = func_00498280(&p->selection, 12, func_004CCF58);
            break;
        case 2:
            found = index_step_previous(&p->selection, 12, func_004CCF58);
            break;
        default:
            found = 0;
            break;
        }
        if (found) {
            func_004CCFE8(p->selection);
            func_004985F0(15);
            p->flags |= 1;
        }
    }
}
