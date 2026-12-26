/* cflags: @ee296 -O2 -G0 */
/* The caller only matches when the record lookup is compiled in the same file. */
#include "net_transfer_record.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

/* The platform inserts a padding byte before the halfwords. */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    s16 f6;
    s16 f8;
    s16 fA;
} Hdr;

extern NetTransferRecordTable net_context_short;
extern void *dme_alloc_zeroed(u32);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 dme_ring_read_pointer(NetTransferQueue *, s32 *);
extern s32 dme_ring_is_wrapped(NetTransferQueue *, s32 *);

/* Returns a transfer record, allocating the table on first use. */
NetStreamRecord *func_01EC9A28__pal(u32 index) {
    if (index < ((NetTransferRecordTable *)net_object_context)->stream_capacity) {
        if (net_context_short.streams == 0) {
            u32 i;

            net_context_short.streams = dme_alloc_zeroed(((NetTransferRecordTable *)net_object_context)->stream_capacity * sizeof(NetStreamRecord));
            if (net_context_short.streams == 0) {
                return 0;
            }
            for (i = 0; i < ((NetTransferRecordTable *)net_object_context)->stream_capacity; i++) {
                net_context_short.streams[i].f0 = 0;
            }
        }
        return &net_context_short.streams[index];
    }
    return 0;
}

s32 net_stream_write_chunk(u8 *arg0, u32 arg1, s32 arg2)
{
    Hdr s;
    s32 sp10;
    s32 sp14;
    NetStreamRecord *e;
    s32 d0;
    s32 d1;

    sp14 = 0;
    sp10 = 0;
    if (arg0 == 0)
        return 0;
    if (arg2 <= 0)
        return 0;
    e = func_01EC9A28__pal(arg1);
    if (e == 0)
        return 0;
    s.f0 = arg1;
    s.f1 = e->has_no_target;
    s.f2 = e->stream_type;
    s.f3 = e->overwrite_oldest;
    s.f4 = e->is_buffered;
    s.fA = arg2;
    d0 = (u32)e->data_end - (u32)e->f10;
    d1 = (u32)e->f18 - (u32)e->f10;
    s.f6 = d0;
    s.f8 = d1;
    libc_memcpy((void *)arg0, &s, 0xC);
    if (dme_ring_is_wrapped(&e->queue, &sp10) != 0)
        return 0;
    if (sp10 != 0) {
        if (dme_ring_normalize(&e->queue, 1) != 0)
            return 0;
        libc_memcpy((void *)e->f10, (void *)e->queue.f10, e->queue.f8);
    }
    if (dme_ring_read_pointer(&e->queue, &sp14) != 0)
        return 0;
    libc_memcpy((void *)(arg0 + 0xC), (void *)sp14, arg2);
    return (s32)((u32)arg2 + 0xC);
}
