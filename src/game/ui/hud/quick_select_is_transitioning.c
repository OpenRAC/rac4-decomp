#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 quick_select_short_view[];
#define D_308108 (D_308108_[0])

/* Returns whether the player's quick select state is not 2. */
s32 quick_select_is_transitioning(s32 player) {
    return *(s32 *)((char *)&quick_select_short + (player * 0xB8)) != 2;
}
