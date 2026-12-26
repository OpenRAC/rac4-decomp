#include "common.h"
#include "names/levels.h"

extern s32 func_L00_0066CC08(void *, s32);
extern void func_L00_0066CD78(s32);
extern s32 func_L00_0066D2C8(s32, s32, void *, s32);

/* Plays the door's moving sound while it is opening or closing and stops it otherwise, keeping
   the handle at pvars +0x98. */
void door_update_sound(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    if (*(s32 *)(pvars + 0x98) != -1 && func_L00_0066CC08(moby, *(s16 *)(pvars + 0x98)) == 0) {
        *(s32 *)(pvars + 0x98) = -1;
    }
    if (moby[0x20] == 2 || moby[0x20] == 4) {
        if (*(s32 *)(pvars + 0x98) == -1) {
            *(s32 *)(pvars + 0x98) = func_L00_0066D2C8(0, 4, moby, 0x2426);
        }
    } else if (*(s32 *)(pvars + 0x98) != -1) {
        func_L00_0066CD78(*(s32 *)(pvars + 0x98));
        *(s32 *)(pvars + 0x98) = -1;
    }
}
