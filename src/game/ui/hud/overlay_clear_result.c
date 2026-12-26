#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s16 overlay_result_code_short_view[];
#define D_2396E4 (D_2396E4_[0])

/* Clears the overlay's result. */
void overlay_clear_result(void) {
    overlay_result_code = 0;
}
