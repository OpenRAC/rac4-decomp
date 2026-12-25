/* cflags: -G0 */
#include "common.h"

/* If the image widget has a texture and its animation object is of type 1 or 8, requests texture
   - 1 from it again; returns 0. */
s32 func_0050E208(u8 *widget) {
    s32 kind;
    u8 *anim;
    if (*(u16 *)(widget + 0x50) != 0) {
        anim = *(u8 **)(widget + 0x58);
        if ((anim != NULL) && ((kind = *(s32 *)anim, ((kind ^ 1) == 0)) || ((kind ^ 8) == 0))) {
            (*(s32 (**)(u8 *, s32))(*(u8 **)(anim + 4) + 8))(anim, *(u16 *)(widget + 0x50) - 1);
        }
    }
    return 0;
}
