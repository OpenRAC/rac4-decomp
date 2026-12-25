/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"
#include "names/net.h"

extern s32 dme_ring_read_span(void *arg0, s32 *arg1);
s32 dme_ring_consume(void *arg0, s32 arg1);
s32 dme_ring_repack(void *arg0, s32 arg1, s32 arg2);
s32 dme_ring_read_pointer(void *arg0, s32 *arg1);
s32 func_01EA73A8(void *arg0, s32 *arg1);
extern s32 net_clock_get(void *);
s32 func_01EC77C0(void *arg0, s32 arg1, s32 arg2, s32 *arg3);
extern s32 D_0016954C[];

/* Sends what is in the link's send queue until it is empty or nothing more goes out; returns the
   first error. */
s32 func_01EC7018(void *link) {
    s32 pending;
    s32 sp4;
    s32 data;
    s32 sent;
    u8 *send_queue;
    s32 t6;
    s32 r;
    s32 e;
    s32 v;
    s32 res;

    send_queue = (u8 *)link + 0x6C;
    data = 0;
    pending = 0;
    sent = 0;
    dme_ring_read_span(send_queue, &pending);
    if (pending == 0) {
        goto zero;
    }
    t6 = *(s32 *)link;
    if (t6 == 1) {
        sp4 = t6;
        func_01EA73A8(send_queue, &sp4);
        if (sp4 != 0) {
            r = dme_ring_repack(send_queue, 1, D_0016954C[0]);
            if (r != 0) {
                res = r;
                goto out;
            }
            dme_ring_read_span(send_queue, &pending);
        }
    }
    do {
        v = dme_ring_read_pointer(send_queue, &data);
        if (v != 0) {
            goto fail;
        }
        sent = 0;
        e = func_01EC77C0(link, data, pending, &sent);
        if (e != 0) {
            res = e;
            goto out;
        }
        if (sent != 0) {
            net_clock_get((u8 *)link + 0x20);
        }
        v = dme_ring_consume(send_queue, sent);
        if (v != 0) {
            goto fail;
        }
        dme_ring_read_span(send_queue, &pending);
    } while (pending != 0 && sent != 0);
zero:
    res = 0;
out:
    return res;
fail:
    res = v;
    goto out;
}
