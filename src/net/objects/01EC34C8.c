/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

extern u8 net_build_timestamp_text[];

/* Returns the address of the buffer at 0x197970. */
void *func_01EC34C8(void) {
    return net_build_timestamp_text;
}
