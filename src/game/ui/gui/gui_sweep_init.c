#include "common.h"
#include "names/game.h"

typedef struct {
    s32 next;
    s32 last;
    s32 first;
    s32 context;
    s32 (*callback)(s32, s32);
} GuiSweep;

/* Sets up an index sweep from first to last that calls callback with context, and returns it. */
void *gui_sweep_init(GuiSweep *sweep, s32 first, s32 last, s32 context, s32 (*callback)(s32, s32)) {
    sweep->first = first;
    sweep->last = last;
    sweep->callback = callback;
    sweep->context = context;
    sweep->next = 0;
    return sweep;
}
