#include "common.h"
#include "names/levels.h"

extern void func_00591BD8(void *, s32, s32);

/* Unless the turning moby is in state 0, 4 or 6, puts it into state 1 and sets the frames left
   from its duration, minus the return frames left when its type is 2. The first argument is
   unused. */
void timed_turner_start(void *arg0, u8 *moby) {
    u8 state = moby[0x20];
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (state != 0 && state != 4 && state != 6) {
        s32 v;
        u8 kind;
        func_00591BD8(moby, 1, -1);
        kind = moby[0x68];
        if (kind == 2) {
            v = (s32)((f32)*(s32 *)(vars + 0x104) * 60.0f) - *(u16 *)(vars + 0x116);
        } else {
            if (kind != 5) {
                return;
            }
            v = (s32)((f32)*(s32 *)(vars + 0x104) * 60.0f);
        }
        *(s16 *)(vars + 0x114) = v;
    }
}
