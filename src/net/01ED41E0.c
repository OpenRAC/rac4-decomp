/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern u32 func_01ED4038();

typedef struct {
    u32 flags;
    u32 size;
    u8 data[0x1F8];
} Rec;

typedef struct {
    u32 head;
    u32 unk4;
    s32 count;
} Hdr;

s32 func_01ED41E0(void *arg0, u8 *arg1, u32 arg2)
{
    Hdr *h = (Hdr *)arg0;
    u32 ret;
    u32 seq;
    u32 start;
    u32 idx;
    u32 i;
    u32 sz;
    u32 f;

    ret = func_01ED4038();
    if (ret == 0)
        return ret;
    if (arg2 < ret)
        return -1;

    seq = h->head & 0x1FFFFFFF;
    start = h->head & 0x3F;
    ret = 0;
    if (h->count == 0)
        return 0;
    idx = start;

    for (i = 0; i < 0x40; i++, idx = (idx + 1) & 0x3F) {
        u8 *base = (u8 *)arg0 + idx * sizeof(Rec);
        Rec *r = (Rec *)(base + 0xC);

        f = r->flags;
        if (f & 0x20000000) {
            func_0011A370(arg1 + ret, r->data, r->size);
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
        func_0011A370(arg1 + ret, r->data, r->size);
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
