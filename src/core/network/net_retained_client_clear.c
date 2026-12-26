#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 net_retained_client_id = -1;
u8 net_retained_client_valid = 0;

/* Clears the flag at `net_retained_client_valid` and resets `net_retained_client_id` to -1. */
void net_retained_client_clear(void) {
    net_retained_client_valid = 0;
    net_retained_client_id = -1;
}
