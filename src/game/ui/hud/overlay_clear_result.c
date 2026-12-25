#include "common.h"
#include "names/game.h"

extern s16 D_2396E4_[];
#define D_2396E4 (D_2396E4_[0])

/* Clears the overlay's result. */
void overlay_clear_result(void) {
    D_2396E4 = 0;
}
