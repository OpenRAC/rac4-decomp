#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 net_retained_client_valid;

// Return `net_retained_client_valid`.
u8 net_retained_client_is_set(void) {
    return net_retained_client_valid;
}
