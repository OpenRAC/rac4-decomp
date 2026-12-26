#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 net_disconnect_done_flag[];
extern u8 net_disconnect_wait_done;

/* Sets the flags at D_001737E1 and `net_disconnect_wait_done`. */
void net_on_disconnect_done(void) {
    net_disconnect_done_flag[0] = 1;
    net_disconnect_wait_done = 1;
}
