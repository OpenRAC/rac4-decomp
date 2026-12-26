#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 net_retained_client_id = -1;
u8 net_retained_client_valid = 0;

/* Stores a value in `net_retained_client_id` and sets the flag at `net_retained_client_valid`. */
void net_retained_client_set(s32 value) {
    net_retained_client_id = value;
    net_retained_client_valid = 1;
}
