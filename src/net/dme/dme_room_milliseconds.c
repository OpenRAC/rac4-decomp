/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x10]; s32 room_time_ms; } DmeRuntime;
typedef struct { char _p0[0x4A4]; s32 time_sync_enabled; } DmeConnection;
extern s32 dme_room_clock_running;
extern DmeRuntime *dme_runtime;
void net_server_clock_advance(s32 *);
/* Returns the room clock in milliseconds, refreshing it first when the clock flag is set.
   Returns 0x2F when the connection has no synchronized time. */
s32 dme_room_milliseconds(DmeConnection *connection) {
    if (connection->time_sync_enabled == 0) {
        return 0x2F;
    }
    if (dme_room_clock_running != 0) {
        net_server_clock_advance(&dme_runtime->room_time_ms);
    }
    return dme_runtime->room_time_ms;
}
