/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 state; char _p4[0x48]; s32 round_trip_mean_us, max_round_trip_ms, min_round_trip_ms; } Obj;
/* For a connection in state 13, copies the words at +0x50, +0x54 and +0x4C to the output in that
   order. Returns 0, 0xD2F3 for a missing or wrong-state connection, or 2 without an output. */
s32 net_connection_get_round_trip_times(Obj *connection, s32 *out) {
    if (connection == 0) {
        return 0xD2F3;
    }
    if (connection->state != 0xD) {
        return 0xD2F3;
    }
    if (out == 0) {
        return 2;
    }
    out[0] = connection->max_round_trip_ms;
    out[1] = connection->min_round_trip_ms;
    out[2] = connection->round_trip_mean_us;
    return 0;
}
