#include "common.h"
#include "names/game.h"

extern void ui_overlays_forget(s32 a, s32 b);
extern void func_004AFA18(void);
extern s32 gui_context_current(void);

/* Releases the slot 0x17 overlay and clears overlay bit 0x100 of the current player. */
void func_004AF9B8(void) {
    func_004AFA18();
    ui_overlays_forget(gui_context_current(), 0x100);
}
