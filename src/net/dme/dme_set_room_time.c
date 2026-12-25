/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 *dme_runtime;

/* Stores the room clock value in the runtime record. */
void dme_set_room_time(s32 time) {
    dme_runtime[4] = time;
}
