#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005BC9B8(void *);
extern s32 func_L00_00607768();
extern s32 func_L00_006D10E0();
extern s32 is_multiplayer;

/* Updates the hero's flag at +0x5F4, which holds back the upper body turn: set while a mapped
   button is down, or always in multiplayer when +0x5F0 is set. */
void hero_update_strafe_flag(u8 *hero) {
    s32 mask;
    s32 d;
    u8 *pad;

    if (func_L00_006D10E0() != 0) {
        func_L00_005BC9B8(hero + 0x5F4);
    } else {
        mask = func_L00_00607768(1, *(s32 *)(hero + 0x2F10));
        pad = *(u8 **)(hero + 0x2F00);
        if (*(s32 *)(pad + 0x1C0) & mask) {
            *(s16 *)(hero + 0x5F4) = 1;
        } else {
            *(s16 *)(hero + 0x5F4) = 0;
        }
        d = is_multiplayer;
        if (d == 1 && *(s32 *)(hero + 0x5F0) != 0) {
            *(s16 *)(hero + 0x5F4) = (s16) d;
        }
    }
}
