#include "common.h"
#include "names/levels.h"

/* Swaps the two words the arguments point to. */
void mp_city_swap_player_ids(s32 *a, s32 *b) {
    s32 temp_v1;

    temp_v1 = *a;
    *a = *b;
    *b = temp_v1;
}
