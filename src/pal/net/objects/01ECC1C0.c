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

extern NetTransferRecordTable D_1B7258;
extern void *dme_alloc_zeroed(u32);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 dme_ring_read_pointer(NetTransferQueue *, s32 *);
extern s32 func_01EA73A8(NetTransferQueue *, s32 *);

/* Returns a transfer record, allocating the table on first use. */
Ent *func_01EC9A28__pal(u32 index) {
    if (index < ((NetTransferRecordTable *)net_object_context)->f10C) {
        if (D_1B7258.f130 == 0) {
            u32 i;

            D_1B7258.f130 = dme_alloc_zeroed(((NetTransferRecordTable *)net_object_context)->f10C * sizeof(Ent));
            if (D_1B7258.f130 == 0) {
                return 0;
            }
            for (i = 0; i < ((NetTransferRecordTable *)net_object_context)->f10C; i++) {
                D_1B7258.f130[i].f0 = 0;
            }
        }
        return &D_1B7258.f130[index];
    }
    return 0;
}

s32 func_01ECC1C0__pal(u8 *arg0, u32 arg1, s32 arg2)
{
    Hdr s;
    s32 sp10;
    s32 sp14;
    Ent *e;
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
    s.f1 = e->f05;
    s.f2 = e->f03;
    s.f3 = e->f01;
    s.f4 = e->f02;
    s.fA = arg2;
    d0 = (u32)e->f14 - (u32)e->f10;
    d1 = (u32)e->f18 - (u32)e->f10;
    s.f6 = d0;
    s.f8 = d1;
    libc_memcpy((void *)arg0, &s, 0xC);
    if (func_01EA73A8(&e->queue, &sp10) != 0)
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
