/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 net_game_world_id;

/* Stores a value in `net_game_world_id`. */
void net_game_set_world_id(s32 value) {
    net_game_world_id = value;
}
