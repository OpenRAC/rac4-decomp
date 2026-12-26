#include "common.h"
#include "names/levels.h"

// Swap the words at a and b.

/* Swaps the two words the arguments point to. */
void mp_city_swap_player_names(s32 *a, s32 *b) {
    s32 t = *a;

    *a = *b;
    *b = t;
}
