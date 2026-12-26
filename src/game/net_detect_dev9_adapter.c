#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

s32 lf_search_module_by_name(void *arg0);
void net_power_off_init();
extern u8 online_session_state[];
extern u8 str_dev9_2[];

/* Calls `lf_search_module_by_name` on `str_dev9_2`; on success sets flag 0x264 and calls `net_power_off_init`, otherwise clears it. Returns the flag. */
u8 net_detect_dev9_adapter(void) {
    if (lf_search_module_by_name(str_dev9_2) >= 0) {
        online_session_state[0x264] = 1;
        net_power_off_init();
    } else {
        online_session_state[0x264] = 0;
    }
    return online_session_state[0x264];
}
