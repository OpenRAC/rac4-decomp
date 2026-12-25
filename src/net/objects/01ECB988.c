/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_ring_append(NetTransferQueue *, u8 *, u32);
extern void *libc_memcpy(void *, const void *, u32);
/* Appends data to a stream that the local client owns and mirrors the queued bytes to the
   stream's buffer. Returns 0x1F when there is not enough room. */
s32 func_01ECB988(u32 id, void *buf, s32 size) {
    s32 free_bytes = 0;
    s32 r;
    Ent *stream;
    NetGroupIndexContext *connection;
    if (id >= ((NetTransferRecordTable *)net_object_context)->f10C) {
        return 0x17;
    }
    if (buf == 0) {
        return 0x17;
    }
    if (size <= 0) {
        return 0x17;
    }
    r = func_01ECC410(&free_bytes, id);
    if (r != 0) {
        return r;
    }
    if (free_bytes < size) {
        return 0x1F;
    }
    stream = func_01EC9A28(id);
    if (stream == 0) {
        return 0x17;
    }
    connection = net_context.f138;
    if (connection == 0) {
        return 8;
    }
    if (connection->f404 != stream->f0C) {
        return 9;
    }
    if (dme_ring_append(&stream->queue, buf, size) != 0) {
        return 0x1F;
    }
    dme_ring_normalize(&stream->queue, 1);
    libc_memcpy((void *)stream->f10, (const void *)stream->queue.f10, stream->queue.f8);
    return 0;
}
