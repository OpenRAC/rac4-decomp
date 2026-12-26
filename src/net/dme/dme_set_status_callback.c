/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_peer_status_callback;
extern s32 dme_peer_status_user;

/* Stores the status callback and its user value. Returns 0. */
s32 dme_set_status_callback(s32 callback, s32 user) {
    dme_peer_status_callback = callback;
    dme_peer_status_user = user;
    return 0;
}
