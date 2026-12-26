#include "common.h"
#include "names/levels.h"
extern s32 turret_get_attack_type(void *);
/* Returns whether the flag at pvars +0x614 is clear, +0x46C is -1, the attack type is not 3 and
   moby byte +0x67 is not 5. */
s32 bot_can_use_default_mode(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    if (pvars[0x614] != 0) return 0;
    if (*(s32 *)(pvars + 0x46C) != -1) return 0;
    if (turret_get_attack_type(moby) == 3) return 0;
    return moby[0x67] != 5;
}
