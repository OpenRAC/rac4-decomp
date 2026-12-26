#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern void sound_stop_moby_voices(void *, s32);
/* Turns a turret, its walker base and that walker's four legs on or off: on restores their
   collision, off removes it, sets flags 0x41 and releases each one's attached state. */
void turret_set_active(u8 *moby, s32 active) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *walker;
    s32 i;
    u8 **leg;
    if (active != 0) {
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    } else {
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        sound_stop_moby_voices(moby, 1);
    }
    walker = *(u8 **)(vars + 0x228);
    if (walker != 0) {
        leg = (u8 **)(*(u8 **)(walker + 0xAC) + 0xD0);
        for (i = 3; i >= 0; i--) {
            if (*leg != 0) {
                if (active != 0) {
                    *(u16 *)(*leg + 0x34) &= 0xFFBE;
                    *(u16 *)(*leg + 0x34) |= *(u16 *)(*(u8 **)(*leg + 0x24) + 0x44) & 0x1000;
                    *(s32 *)(*leg + 0x98) = *(s32 *)(*(u8 **)(*leg + 0x24) + 0x10);
                } else {
                    *(u16 *)(*leg + 0x34) |= 0x41;
                    *(u16 *)(*leg + 0x34) &= 0xEFFF;
                    *(s32 *)(*leg + 0x98) = 0;
                    sound_stop_moby_voices(*leg, 1);
                }
            }
            leg++;
        }
    }
}
