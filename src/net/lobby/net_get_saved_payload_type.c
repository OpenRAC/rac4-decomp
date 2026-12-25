/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_saved_payload_type;

/* Writes the type of the saved payload to the given address. */
void net_get_saved_payload_type(s32 *out_type) {
    *out_type = net_saved_payload_type;
}
