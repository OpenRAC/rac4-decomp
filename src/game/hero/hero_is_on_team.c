#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x2F14];
    s32 team;
} Hero;

/* Returns 1 when the hero's team is the given team and is not 10. */
s64 hero_is_on_team(Hero *hero, s32 team) {
    s32 same;
    s64 result = 0;

    if (hero->team != 10) {
        same = (hero->team ^ team) == 0;
        result = same;
    }
    return result;
}
