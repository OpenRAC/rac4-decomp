#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern void *func_004D7250(s32);
extern void func_00501498(void *);
extern s32 func_00505C90(void *);
extern void func_00497980(s32);
u8 D_0021FC11 = 0;

/* Reset the selected slot while preserving the active slot and notification flag. */
void func_004D73C8(s32 index)
{
    s32 saved = gui_context_current();
    gui_context_select(index);
    func_00501498(func_004D7250(index));
    func_00505C90(func_004D7250(index));
    gui_context_select(saved);
    if (!D_0021FC11)
        func_00497980(11);
    else
        D_0021FC11 = 0;
}
