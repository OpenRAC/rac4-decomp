/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_005BC980(void *);
extern s32 D_00223290_[];
#define D_00223290 (D_00223290_[0])

/* Calls a setup routine on a fixed global block. */
void shield_tick_timer(void) {
    func_L00_005BC980(&D_00223290);
}
