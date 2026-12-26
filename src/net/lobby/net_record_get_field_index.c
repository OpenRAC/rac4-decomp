/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_record_find_index(s32, u16);

/* Forwards to `net_record_find_index`. */
s32 net_record_get_field_index(s32 record, u16 id) {
    return net_record_find_index(record, id);
}
