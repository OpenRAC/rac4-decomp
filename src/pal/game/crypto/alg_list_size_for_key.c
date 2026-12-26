/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_005088D0. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 alg_pool_owner_type[];

/* Scans the null-terminated list up to the owner record tagged `alg_pool_owner_type` for key. Returns 0
   when key is absent or the second list already ends in an owner record; else the match count
   plus the stop index plus 2, with the second list's length in *other_length. */
s32 alg_list_size_for_key(void ***list, void ***other_list, void *key, s32 *other_length) {
    s32 i;
    s32 matches;
    void *t;

    i = 0;
    matches = 0;
    for (; *list != 0; list++, i++) {
        t = **list;
        if (t == key) {
            matches++;
        }
        if (t == alg_pool_owner_type) {
            break;
        }
    }
    if (matches == 0) {
        return 0;
    }
    matches += i + 2;
    i = 0;
    if (other_list != 0) {
        for (; other_list[i] != 0; i++) {
        }
        if (*other_list[i - 1] == alg_pool_owner_type) {
            return 0;
        }
    }
    *other_length = i;
    return matches;
}
