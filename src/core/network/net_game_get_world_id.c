/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 net_game_world_id;

/* Returns the value in `net_game_world_id`. */
s32 net_game_get_world_id(void) {
    return net_game_world_id;
}
