#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 multiplayer_match_mode;

typedef struct WalkerLegs { u8 pad[0x50]; s32 leg_ids[6]; f32 leg_timers[4]; } WalkerLegs;

/* In single player mode 1, returns true when `leg` is one of the walker legs, the point is not
   above that foot by more than 0.5 and the leg timer (or the vehicle vertical speed in state 3)
   is under 1/60. */
s32 walker_is_planted_leg_contact(u8 *moby, s32 leg, u8 *contact) {
    u8 *vars;
    u8 *legs;
    u8 *legs_vars;
    u8 *e;
    s32 i;
    s8 k;
    f32 f;
    f32 lim;
    s32 too_high;

    if (multiplayer_match_mode != 1) {
        return 0;
    }
    vars = *(u8 **)(moby + 0xAC);
    legs = *(u8 **)(vars + 0x2F4);
    if (legs == NULL) {
        return 0;
    }
    legs_vars = *(u8 **)(legs + 0xAC);
    for (i = 0; i < 4; i++) {
        if (leg == *(s32 *)(legs_vars + 0xD0 + i * 4)) {
            break;
        }
    }
    if (i == 4) {
        return 0;
    }
    too_high = *(f32 *)(legs_vars + 0x278 + i * 16) + 0.5f < *(f32 *)(contact + 0xA8);
    if ((u8)too_high) {
        return 0;
    }
    if ((*(u8 **)(vars + 0x2F4))[0x20] == 3) {
        lim = 0.016666668f;
        if (*(f32 *)(*(u8 **)(vars + 0x2E0) + 0x258) < lim) {
            return 1;
        }
        return 0;
    }
    k = (legs_vars + i)[0x2C4];
    if (k == -1) {
        return 0;
    }
    if (((WalkerLegs *)legs_vars)->leg_ids[k] != i) {
        return 0;
    }
    lim = 0.016666668f;
    if (((WalkerLegs *)legs_vars)->leg_timers[k] < lim) {
        return 1;
    }
    return 0;
}
