#include "common.h"
#include "names/levels.h"
/* Advances the monitor picture's scroll position at pvars +8 by the speed at +0xC, wrapping past
   1. */
void monitor_scroll_advance(void *moby) {
    f32 scroll;
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    scroll = (*(f32 *)((u8 *)(vars) + 8)) + (*(f32 *)((u8 *)(vars) + 0xC));
    (*(f32 *)((u8 *)(vars) + 8)) = scroll;
    if (scroll > 1.0f) {
        (*(f32 *)((u8 *)(vars) + 8)) = (f32) (scroll - 1.0f);
    }
}
