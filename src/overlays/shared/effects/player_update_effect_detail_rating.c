/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Hero Hero;
struct Hero {
    char _p0[0x2650];
    s32 rating;
};

s32 effect_detail_rate_for_player();

/* Stores the rating of the object at offset 0x2650. */
s32 player_update_effect_detail_rating(Hero *player) {
    s32 rating = effect_detail_rate_for_player();

    player->rating = rating;
    return rating;
}
