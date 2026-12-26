/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"

/* Returns through the first argument the free space of an open stream's queue. Returns 9 when
   the stream is not ready. */
s32 net_stream_get_free_space(s32 *free_bytes, u32 stream_id) {
    s32 value = 0;
    NetStreamRecord *stream;
    s32 r;
    if (free_bytes == 0) {
        return 0x17;
    }
    *free_bytes = 0;
    stream = net_stream_table_get(stream_id);
    if (stream == 0) {
        return 0x17;
    }
    if (stream->f0 != 2) {
        return 9;
    }
    if (stream->close_pending != 0) {
        return 9;
    }
    if (&stream->queue == 0) {
        return 9;
    }
    if (dme_ring_free(&stream->queue, &value) == 0) {
        *free_bytes = value;
        return 0;
    }
    return 9;
}
