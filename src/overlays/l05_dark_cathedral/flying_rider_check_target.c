#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 func_L01_005A2F40(void *, void *);
extern void *hero_find_by_moby(s32);
extern void flying_rider_measure_target(void *);
extern void moby_set_state(void *, s32, s32);

/* Track the entity selected by vars+0x320 and compare its current action. */
s32 flying_rider_check_target(u8 *moby) {
    u8 *vars;
    u32 address;
    s32 prev;
    s32 ok;

    vars = *(u8 **)(moby + 0xAC);
    if (func_L01_005A2F40(moby, vars + 0x310) == 0) {
        goto cleared;
    }
    address = (u32)hero_find_by_moby(*(s32 *)(vars + 0x320));
    if (address == 0) {
        /* The disc reads these offsets when the lookup returns zero. */
        ok = 0;
        if (*(s32 *)(address + 0x25D4) == 0xF ||
            *(s32 *)(address + 0x25CC) == 0x27 ||
            *(s32 *)(address + 0x25CC) == 0x28 ||
            *(s32 *)(address + 0x25CC) == 0x29 ||
            *(s32 *)(address + 0x25CC) == 0x2A ||
            *(s32 *)(address + 0x25CC) == 0x3E ||
            *(s32 *)(address + 0x25CC) == 0x3F) {
            ok = 1;
        }
        if ((ok & 0xFF) == 0) {
            goto cleared;
        }
    }
    prev = *(s32 *)(vars + 0x470);
    if (prev == (s32)address && *(s32 *)(vars + 0x474) == *(s32 *)(address + 0x4A0)) {
        return 1;
    }
    if (prev != 0 || *(s32 *)(vars + 0x474) != 0) {
        moby_set_state(moby, 8, 7);
        return 1;
    }
    *(s32 *)(vars + 0x470) = (s32)address;
    *(s32 *)(vars + 0x474) = *(s32 *)(address + 0x4A0);
    flying_rider_measure_target(moby);
    return 1;
cleared:
    *(s32 *)(vars + 0x470) = 0;
    *(s32 *)(vars + 0x474) = 0;
    return 0;
}
