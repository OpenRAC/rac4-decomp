/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_heap_free(s32 *);
extern s32 net_link_scratch_buffer[];
extern u32 net_link_scratch_buffer_size[];

/* Stores arg0 in `net_link_scratch_buffer_size` once `dme_heap_calloc` accepts it, after clearing the slot at `net_link_scratch_buffer` through `dme_heap_free`. */
s32 net_session_grow_packet_buffer(u32 arg0) {
    s32 r;

    if (arg0 == 0) {
        return 2;
    }
    if (net_link_scratch_buffer_size[0] < arg0) {
        if (net_link_scratch_buffer[0] != 0) {
            dme_heap_free(net_link_scratch_buffer);
        }
        r = dme_heap_calloc(net_link_scratch_buffer, arg0);
        if (r != 0) {
            return r;
        }
        net_link_scratch_buffer_size[0] = arg0;
    }
    return 0;
}
