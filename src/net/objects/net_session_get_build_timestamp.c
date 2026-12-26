/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 net_build_timestamp_text[];

/* Returns the address of the buffer at 0x197970. */
void *net_session_get_build_timestamp(void) {
    return net_build_timestamp_text;
}
