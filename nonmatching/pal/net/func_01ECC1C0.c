/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. Stock verdict: BYTES 1/296 (1 words differ).
 * Positional PAL relocation audit: 7/7 references agree in both carriers.
 * The early length branch at +0x34 is likely in this build.
 * The output needs 0xC plus the positive payload length in writable bytes and the transfer
 * entry needs valid backing storage. The copied 0xC-byte header includes the native padding
 * byte at +0x5, whose value is unspecified.
 * Reconcile the queue view used by 01EA73A8 and 01EA72C8 with their existing C definitions
 * before landing.
 * Additional whole-file optimization, scheduling, EE29 and EE32 profile checks did not improve the retained branch difference.
 * From the clone root:
 * python tools/check_func.py --version pal func_01ECC1C0__pal nonmatching/pal/net/func_01ECC1C0.c --diff
 */
#include "net_transfer_record.h"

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

extern void *func_0011A370(void *, const void *, u32);
extern s32 func_01EA72C8(NetTransferQueue *, s32 *);
extern s32 func_01EA73A8(NetTransferQueue *, s32 *);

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
    e = func_01EC9A28(arg1);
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
    func_0011A370((void *)arg0, &s, 0xC);
    if (func_01EA73A8(&e->queue, &sp10) != 0)
        return 0;
    if (sp10 != 0) {
        if (func_01EA70B0(&e->queue, 1) != 0)
            return 0;
        func_0011A370((void *)e->f10, (void *)e->queue.f10, e->queue.f8);
    }
    if (func_01EA72C8(&e->queue, &sp14) != 0)
        return 0;
    func_0011A370((void *)(arg0 + 0xC), (void *)sp14, arg2);
    return (s32)((u32)arg2 + 0xC);
}
