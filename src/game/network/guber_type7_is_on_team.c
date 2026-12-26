#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x28];
    s32 team;
} GuberTypeSeven;

/* Returns 1 when the word at +0x28 equals the given team and is not 10 (no team), else 0. */
s64 guber_type7_is_on_team(GuberTypeSeven *guber, s32 team) {
    s32 v;
    s64 result = 0;

    if (guber->team != 10) {
        v = (guber->team ^ team) == 0;
        result = v;
    }
    return result;
}
