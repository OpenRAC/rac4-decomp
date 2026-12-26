#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 net_retained_client_id;

// Return `net_retained_client_id`.
s32 net_retained_client_get_id(void) {
    return net_retained_client_id;
}
