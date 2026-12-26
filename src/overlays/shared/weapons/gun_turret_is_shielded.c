#include "common.h"
#include "names/levels.h"
/* Returns 1 when the turret is shielded: its target is a moby of class 0x20EC whose pvar byte
   0x1F3 is clear, pvar halfword 0x76 is zero and byte 0x281 is set. */
s32 gun_turret_is_shielded(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    u8 *target = *(u8 **)(vars + 0x254);
    if (target == 0 || *(s16 *)(target + 0xBC) != 0x20EC) return 0;
    if (*(u8 *)(*(u8 **)(target + 0xAC) + 0x1F3) != 0) return 0;
    if (*(s16 *)(vars + 0x76) != 0) return 0;
    return *(u8 *)(vars + 0x281) != 0;
}
