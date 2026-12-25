/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_003E5C78 (NTSC-U func_003E5B30, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

/* Clamps the float at value to the range from lo to hi. */
void clamp_f32_in_place(f32 *value, f32 lo, f32 hi) {
    *value = (*value < lo) ? lo : *value;
    *value = (hi < *value) ? hi : *value;
}
