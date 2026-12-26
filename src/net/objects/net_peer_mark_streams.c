/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 *net_stream_record_get(u32);
extern u8 *net_object_context[];

// Marks the flag byte of each of the object's entries, from its index at 0x10 on, when that index is below the limit at 0x10C in the context.
void net_peer_mark_streams(u32 *arg0) {
    u32 i;
    u8 *p;
    if (arg0 != 0 && arg0[4] < *(u32 *)(net_object_context[0] + 0x10C)) {
        for (i = 0; i < arg0[5]; i++) {
            p = net_stream_record_get(i + arg0[4]);
            if (p != 0) {
                *p = 1;
            }
        }
    }
}
