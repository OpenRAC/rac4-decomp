#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 squad_reset();
extern u8 squad_state_short_view[];
#define D_26F430 (D_26F430_[0])

/* Returns the address of the squad state, resetting it first when it is not yet on. */
s32 squad_get(void) {
    if (squad_state_short == 0) {
        squad_reset();
    }
    return (s32) &squad_state_short;
}
