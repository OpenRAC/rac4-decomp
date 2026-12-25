/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004978C0(s32);
u32 func_00498A98(s32, s32);
s32 gui_context_current();

/* Returns the color func_00498A98 gives for the weapon in quick-select slot `slot` in the current
   context. */
u32 func_004C2EE0(s32 slot, s32 highlighted) {
    s32 context;

    context = gui_context_current();
    return func_00498A98(context, func_004978C0(slot));
}
