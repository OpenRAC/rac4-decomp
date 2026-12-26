#include "common.h"
#include "names/levels.h"

extern void *func_L00_005BD3C0(s16);
extern void func_L00_0066CD78(s32);

/* Clears the gun turret's firing state (several counters and six flag bytes in its pvars) and
   releases its handle at 0x272, probably a sound, if the turret still owns it. */
void gun_turret_clear_fire_state(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s32 i;
    *(u8 *)(vars + 0x225) = 0;
    *(s32 *)(vars + 0x244) = 0;
    *(s32 *)(vars + 0x248) = 0;
    *(s32 *)(vars + 0x24C) = 0;
    *(s32 *)(vars + 0x250) = 0;
    *(f32 *)(vars + 0x258) = *(f32 *)((u8 *)moby + 0xF8);
    *(s32 *)(vars + 0x25C) = 0;
    *(s32 *)(vars + 0x260) = 0;
    *(s32 *)(vars + 0x264) = 0;
    {
        u8 *cursor = vars + 0x27D;
        i = 5;
        do {
            *cursor-- = 0;
            i--;
        } while (i >= 0);
    }
    vars[0x27E] = 0;
    {
        void *sound = func_L00_005BD3C0(*(s16 *)(vars + 0x272));
        if (sound != 0 && moby == *(void **)((u8 *)sound + 0x1C) && *(u8 *)((u8 *)sound + 0x10) != 0) {
            func_L00_0066CD78(*(s16 *)(vars + 0x272));
            *(s16 *)(vars + 0x272) = -1;
        }
    }
}
