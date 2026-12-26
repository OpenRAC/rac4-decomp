/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_transfer_record.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 type;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u16 offset;
    u16 end;
    u16 size;
} Msg;

extern s32 dme_alloc_zeroed(u32);
extern void libc_memcpy(void *, void *, s32);
extern s32 dme_ring_is_wrapped(NetTransferQueue *, s32 *);
extern s32 dme_ring_read_pointer(NetTransferQueue *, s32 *);

/* Returns the transfer record at an index, making the table of records on first use. */
NetStreamRecord *net_stream_table_get(u32 i) {
    if (i < ((NetTransferRecordTable *)net_object_context)->stream_capacity) {
        if (net_context.streams == 0) {
            u32 j;
            net_context.streams = (NetStreamRecord *)dme_alloc_zeroed(((NetTransferRecordTable *)net_object_context)->stream_capacity * sizeof(NetStreamRecord));
            if (net_context.streams == 0) {
                return 0;
            }
            for (j = 0; j < ((NetTransferRecordTable *)net_object_context)->stream_capacity; j++) {
                net_context.streams[j].f0 = 0;
            }
        }
        return &net_context.streams[i];
    }
    return 0;
}

/* Write a header for the record of the given type followed by its queued data into out.
   Returns the number of bytes written, or 0 if there is nothing to send. */
s32 net_stream_write_chunk(u8 *out, s32 type, s32 size)
{
    s32 data = 0;
    Msg msg;
    s32 avail = 0;
    NetStreamRecord *rec;
    s32 base;
    s32 used;
    s32 end;

    if (out == 0) {
        return 0;
    }
    if (size <= 0) {
        return 0;
    }
    rec = net_stream_table_get(type);
    if (rec == 0) {
        return 0;
    }
    msg.type = type;
    msg.b1 = rec->has_no_target;
    msg.b2 = rec->stream_type;
    msg.b3 = rec->overwrite_oldest;
    msg.b4 = rec->is_buffered;
    msg.size = size;
    base = rec->f10;
    used = rec->data_end - base;
    end = rec->f18 - base;
    msg.offset = used;
    msg.end = end;
    libc_memcpy(out, &msg, 0xC);
    if (dme_ring_is_wrapped(&rec->queue, &avail) != 0) {
        return 0;
    }
    if (avail != 0) {
        if (dme_ring_normalize(&rec->queue, 1) != 0) {
            return 0;
        }
        libc_memcpy((void *)rec->f10, (void *)rec->queue.f10, rec->queue.f8);
    }
    if (dme_ring_read_pointer(&rec->queue, &data) != 0) {
        return 0;
    }
    libc_memcpy(out + 0xC, (void *)data, size);
    return size + 0xC;
}
