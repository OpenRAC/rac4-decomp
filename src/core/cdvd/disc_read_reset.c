/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 disc_read_request_short[];

/* Clears the pending state and flags of the background disc read. */
void disc_read_reset(void) {
    s32 *request = disc_read_request_short;

    request[1] = 0;
    request[2] = 0;
}
