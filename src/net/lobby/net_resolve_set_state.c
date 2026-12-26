/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_resolve_state;

/* Stores a value in `net_resolve_state`. */
void net_resolve_set_state(s32 value) {
    net_resolve_state = value;
}
