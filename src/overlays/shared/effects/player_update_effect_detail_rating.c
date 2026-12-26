/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Hero Hero;
struct Hero {
    char _p0[0x2650];
    s32 rating;
};

s32 func_L01_00677CE0();

/* Stores the rating of the object at offset 0x2650. */
void player_update_effect_detail_rating(Hero *player) {
    player->rating = func_L01_00677CE0();
}
