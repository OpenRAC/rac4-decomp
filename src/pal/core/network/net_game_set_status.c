/* cflags: -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern s32 net_game_status;

/* Stores a value in `net_game_status`. */
void net_game_set_status(s32 value)
{
    net_game_status = value;
}
