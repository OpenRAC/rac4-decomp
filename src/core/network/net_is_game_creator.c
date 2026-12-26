/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 net_game_creator_flag;

/* Returns the byte at `net_game_creator_flag`. */
u8 net_is_game_creator(void) {
    return net_game_creator_flag;
}
