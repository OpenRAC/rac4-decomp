/* cflags: @ee296 -O2 -G0 */
#include "net_transfer.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"


extern s32 net_send_ring_ntsc;
extern void *libc_memcpy(void *, const void *, u32);

/* Copies a request and its vectors into the reserved transfer buffers. */
s32 net_queue_record(void *request, s32 size, void *vectors) {
    u8 *first;
    s32 firstSize;
    u8 *second;
    s32 secondSize;
    NetTransferList *list = vectors;
    u8 *dst;
    s32 available;
    u8 *src;
    s32 remaining;
    s32 n;
    s32 i;

    /* Empty lists may use word-array backing for total and count. */
    if (net_ring_reserve((NetTransferRing *)net_send_ring_ntsc,
                      (s32)((u32)size + (u32)*(s32 *)((u8 *)vectors + sizeof(list->v))),
                      &first, &firstSize, &second, &secondSize) != 0) {
        return -0x222;
    }
    src = request;
    remaining = size;
    dst = first;
    available = firstSize;
    if (src != 0 && remaining > 0) {
        n = remaining < available ? remaining : available;
        if (n != 0) {
            libc_memcpy(dst, src, n);
            dst += n;
            src += n;
            remaining -= n;
            available -= n;
        }
        if (available == 0) {
            dst = second;
            available = secondSize;
        }
        if (remaining != 0) {
            libc_memcpy(dst, src, remaining);
            dst += remaining;
            available -= remaining;
        }
    }
    for (i = 0; i < *(s32 *)((u8 *)vectors + sizeof(list->v) + sizeof(list->total)); ) {
        src = list->v[i].p;
        remaining = list->v[i].n;
        i++;
        if (src != 0 && remaining > 0) {
            n = remaining < available ? remaining : available;
            if (n != 0) {
                libc_memcpy(dst, src, n);
                dst += n;
                src += n;
                remaining -= n;
                available -= n;
            }
            if (available == 0) {
                dst = second;
                available = secondSize;
            }
            if (remaining != 0) {
                libc_memcpy(dst, src, remaining);
                dst += remaining;
                available -= remaining;
            }
        }
    }
    net_ring_commit_record(net_send_ring_ntsc, first, second);
    return 0;
}
