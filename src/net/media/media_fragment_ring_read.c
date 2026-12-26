/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern u32 media_fragment_ring_find_message();

typedef struct {
    u32 flags;
    u32 size;
    u8 data[0x1F8];
} Rec;

typedef struct {
    u32 head;
    u32 unk4;
    s32 count;
} FragmentRingHeader;

/* Copies the next complete fragmented message from the ring into `dst`. Returns its length, 0
   if none is complete, or -1 when `capacity` bytes are too few. */
s32 media_fragment_ring_read(void *ring, u8 *dst, u32 capacity)
{
    FragmentRingHeader *h = (FragmentRingHeader *)ring;
    u32 ret;
    u32 seq;
    u32 start;
    u32 idx;
    u32 i;
    u32 sz;
    u32 f;

    ret = media_fragment_ring_find_message();
    if (ret == 0)
        return ret;
    if (capacity < ret)
        return -1;

    seq = h->head & 0x1FFFFFFF;
    start = h->head & 0x3F;
    ret = 0;
    if (h->count == 0)
        return 0;
    idx = start;

    for (i = 0; i < 0x40; i++, idx = (idx + 1) & 0x3F) {
        u8 *base = (u8 *)ring + idx * sizeof(Rec);
        Rec *r = (Rec *)(base + 0xC);

        f = r->flags;
        if (f & 0x20000000) {
            libc_memcpy(dst + ret, r->data, r->size);
            sz = r->size;
            ret += sz;
            r->size = 0;
            f = r->flags;
            seq = f & 0x1FFFFFFF;
            seq = seq + 1;
            h->count--;
            continue;
        }
        if (ret == 0 || r->size == 0 || seq != (r->flags & 0x1FFFFFFF)) {
            ret = 0;
            continue;
        }
        libc_memcpy(dst + ret, r->data, r->size);
        start = r->size;
        ret += start;
        r->size = 0;
        h->count--;
        if (r->flags & 0x40000000)
            break;
        seq++;
    }

    if (i == 0x40)
        ret = 0;
    if (ret != 0)
        h->head = seq + 1;
    return ret;
}
