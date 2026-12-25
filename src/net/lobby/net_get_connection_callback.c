/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_connection_callback;

/* Returns the registered connection callback. */
s32 net_get_connection_callback(void) {
    return net_connection_callback;
}
