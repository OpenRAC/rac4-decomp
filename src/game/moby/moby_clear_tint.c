#include "common.h"
#include "names/game.h"

extern void moby_set_rgb(void *, s32, s32, s32);
extern void *moby_get_tint_vars(void *);
/* Ends a moby's color tint: restores the saved RGB, and the saved alpha too when flag 1 of the
   tint state is set. Uses the moby's own tint state when none is passed, and does nothing when
   no tint is active. */
void moby_clear_tint(void *moby, void *tint) {
    void *state = tint;
    s32 mode, saved_color, green, blue, alpha;
    if (!state) { state = moby_get_tint_vars(moby); if (!state) return; }
    mode = *(s16 *)((u8 *)state + 2);
    if (mode == 0) return;
    saved_color = *(s32 *)((u8 *)state + 8);
    *(s16 *)((u8 *)state + 2) = 0;
    blue = (saved_color >> 16) & 0xFF;
    green = (saved_color >> 8) & 0xFF;
    alpha = (s32)((u32)saved_color >> 24);
    moby_set_rgb(moby, saved_color & 0xFF, green, blue);
    if ((*(s32 *)((u8 *)state + 0xC) & 1) != 0) *(u8 *)((u8 *)moby + 0x23) = (u8)alpha;
}
