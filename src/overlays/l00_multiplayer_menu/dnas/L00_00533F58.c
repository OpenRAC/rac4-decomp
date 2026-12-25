/* cflags: @ee296 -O2 -G0 */
/* Donor: src/overlays/l00_multiplayer_menu/dnas/L00_004F92E0.c at 3e23bca0. */
#include "common.h"
#include "names/levels.h"

typedef s32 (*Action)(u32, u32, u32, s32, const void *);
extern Action D_L00_004A2FF0[];
extern s32 alg_mask_nibbles(u32);

/* Applies the selected operations to a local block. */
s32 func_L00_00533F58(u32 source, u32 destination, u32 offset, u32 mode, s32 count, const void *payload) {
    s32 i;
    s32 actions = alg_mask_nibbles(mode);
    s32 length = (u32)actions >> 28;

    for (i = 0; i < length; ++i) {
        D_L00_004A2FF0[(actions >> (i * 4)) & 15](source, destination, offset, count, payload);
    }
    return 0;
}
