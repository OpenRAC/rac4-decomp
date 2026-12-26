/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 net_game_status;

/* Returns the value in `net_game_status`. */
s32 net_game_get_status(void) {
    return net_game_status;
}
