/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

/* PAL donor: src/overlays/l00_multiplayer_menu/L00_004F92E0.c at 3e23bca0. */

typedef s32 (*Action)(u32, u32, u32, s32, const void *);
extern Action D_L00_004A2FD0[];
extern s32 func_L00_00545C48(u32);

s32 func_L00_00533830(u32 source, u32 destination, u32 offset, u32 mode, s32 count, const void *payload) {
    s32 i;
    s32 actions = func_L00_00545C48(mode);
    s32 length = (u32)actions >> 28;

    for (i = 0; i < length; ++i) {
        D_L00_004A2FD0[(actions >> (i * 4)) & 15](source, destination, offset, count, payload);
    }
    return 0;
}
