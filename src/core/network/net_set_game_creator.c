/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 net_game_creator_flag;

/* Stores a byte at `net_game_creator_flag`. */
void net_set_game_creator(u8 val) {
    net_game_creator_flag = val;
}
