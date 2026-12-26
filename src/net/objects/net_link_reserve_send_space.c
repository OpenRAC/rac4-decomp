/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_ring_repack(s32 arg0, s32 arg1, s32 arg2);
extern s32 dme_ring_write_span(s32 arg0, u32 *arg1);
extern s32 net_link_flush_send(s32 arg0);
extern s32 net_link_scratch_buffer[];

/* Makes sure the link's send queue has this many bytes free, flushing and compacting it if not.
   Returns 0xCB2C when there is still too little room. */
s32 net_link_reserve_send_space(s32 link, u32 size) {
    u32 free_bytes;
    s32 send_queue;
    s32 flush_result;
    s32 result;
    s32 s;

    send_queue = link + 0x6C;
    free_bytes = 0;
    dme_ring_write_span(send_queue, &free_bytes);
    if (free_bytes < size) {
        flush_result = net_link_flush_send(link);
        if (flush_result != 0) {
            return flush_result;
        }
        result = dme_ring_repack(send_queue, 1, net_link_scratch_buffer[0]);
        if (result != 0) {
            return result;
        }
        dme_ring_write_span(send_queue, &free_bytes);
        s = 0xCB2C;
        if (free_bytes < size) {
            return s;
        }
    }
    return 0;
}
