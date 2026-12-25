/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"

/* Returns through the first argument the free space of an open stream's queue. Returns 9 when
   the stream is not ready. */
s32 func_01ECC410(s32 *free_bytes, u32 stream_id) {
    s32 value = 0;
    Ent *stream;
    s32 r;
    if (free_bytes == 0) {
        return 0x17;
    }
    *free_bytes = 0;
    stream = func_01EC9A28(stream_id);
    if (stream == 0) {
        return 0x17;
    }
    if (stream->f0 != 2) {
        return 9;
    }
    if (stream->f04 != 0) {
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
