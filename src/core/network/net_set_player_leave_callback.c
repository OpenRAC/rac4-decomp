#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 net_player_leave_callback;

// Store the argument in `net_player_leave_callback`.
void net_set_player_leave_callback(s32 arg0) {
    net_player_leave_callback = arg0;
}
