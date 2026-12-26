#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 D_0021EE18;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 title_get_two_player_choice(void);

/* Whether the operation is ready: `title_get_two_player_choice`() == 1 while D_0021EE18 is set,
 * else D_0021EDD8 == 1 when `is_online_game` is clear. The 64-bit result is what gives
 * retail's copy of the comparison into $v1. */
s64 func_004CA8E8(void)
{
    s32 t;
    s64 r;
    if (D_0021EE18) {
        return title_get_two_player_choice() == 1;
    }
    r = 0;
    if (is_online_game == 0) {
        t = D_0021EDD8 == 1;
        r = t;
    }
    return r;
}
