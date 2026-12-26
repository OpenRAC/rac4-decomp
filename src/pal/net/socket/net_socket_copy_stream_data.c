/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_transfer.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Buffer Buffer;
struct Buffer {
    u8 pad00[20];
    s32 flags;
    u8 *first, *second;
    s32 firstSize, secondSize, consumed;
    Buffer *next;
};
typedef struct {
    s32 id, flags;
    u8 pad08[8];
    s32 handle;
    u8 pad14[20];
    s32 direct, waiting, reserved;
    Buffer *buffer, *queue;
} Receiver;
extern u8 *net_receive_ring;
extern void *libc_memset(void *, s32, u32);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 net_ring_release(u8 *, u8 *, u8 *);

/* Drain payload spans across queued buffers and schedule another direct read. */
s32 net_socket_copy_stream_data(s32 arg0, s32 arg1, Receiver *receiver, u8 *out, s32 capacity, s32 *flags)
{
    struct { s32 op, handle, size; } request;
    NetTransferList vectors;
    Buffer *buffer;
    s32 copied = 0;

    while (capacity > 0) {
        u8 *first, *second;
        s32 firstSize, secondSize;
        buffer = receiver->direct ? receiver->buffer : receiver->queue;
        if (!buffer || (!buffer->first && !buffer->firstSize))
            break;
        first = second = NULL;
        firstSize = secondSize = 0;
        if (buffer->consumed + 48 < buffer->firstSize) {
            first = buffer->first + buffer->consumed + 48;
            firstSize = buffer->firstSize - buffer->consumed - 48;
            second = buffer->second;
            secondSize = buffer->secondSize;
        } else if (buffer->secondSize > 0) {
            s32 offset = buffer->consumed - buffer->firstSize;
            first = buffer->second + (offset + 48);
            firstSize = buffer->secondSize - offset - 48;
            secondSize = 0;
        }
        if (first && firstSize > 0) {
            s32 size = firstSize < capacity ? firstSize : capacity;
            libc_memcpy(out, first, size);
            capacity -= size;
            copied += size;
            out += size;
            buffer->consumed += size;
            if (second && secondSize > 0 && capacity > 0) {
                size = secondSize < capacity ? secondSize : capacity;
                libc_memcpy(out, second, size);
                capacity -= size;
                copied += size;
                out += size;
                buffer->consumed += size;
            }
        }
        receiver->flags = buffer->flags;
        if (buffer->firstSize + buffer->secondSize <= buffer->consumed + 48) {
            if (receiver->direct) {
                libc_memset(receiver->buffer, 0, sizeof(Buffer));
            } else {
                net_ring_release(net_receive_ring, buffer->first, buffer->second);
                receiver->queue = receiver->queue->next;
            }
        }
    }
    if ((receiver->flags & 4) && !copied)
        *flags = receiver->flags;
    else
        *flags = receiver->flags & ~4;
    if (receiver->direct) {
        buffer = receiver->buffer;
        if (!receiver->waiting && !buffer->first && !buffer->firstSize) {
            request.op = 14;
            request.handle = receiver->handle;
            request.size = capacity;
            vectors.count = 0;
            vectors.total = 0;
            if (!net_queue_record(&request, sizeof(request), &vectors))
                receiver->waiting = 1;
        }
    }
    return copied;
}
