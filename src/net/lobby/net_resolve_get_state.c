/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_resolve_state;

/* Returns the value in `net_resolve_state`. */
s32 net_resolve_get_state(void) {
    return net_resolve_state;
}
