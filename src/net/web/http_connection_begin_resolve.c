/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 http_connection_set_state(s32, s32);

/* Sets the connection to state 3. */
s32 http_connection_begin_resolve(s32 connection) {
    return http_connection_set_state(connection, 3);
}
