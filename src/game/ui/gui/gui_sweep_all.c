/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct GuiSweep GuiSweep;
struct GuiSweep {
    char _p0[0x4];
    u32 last;
    u32 first;
    s32 context;
    s32 (*callback)();
};

/* Calls the sweep's callback for every index from its first to its last; returns 1 if any call
   returned nonzero. */
s32 gui_sweep_all(GuiSweep *sweep) {
    s32 any;
    u32 temp_a1;
    u32 index;

    index = sweep->first;
    any = 0;
    if ((u32) sweep->last >= index) {
        do {
            temp_a1 = index;
            index += 1;
            any |= sweep->callback(sweep->context, temp_a1) != 0;
        } while ((u32) sweep->last >= index);
    }
    return any;
}
