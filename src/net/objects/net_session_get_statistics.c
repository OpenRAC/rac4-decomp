/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    f32 fC;
    f32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    s32 f20;
    f32 f24;
    f32 f28;
    s32 f2C;
    f32 f30;
    f32 f34;
} Stats;

extern s32 net_session_lock(void);
extern s32 net_session_unlock(void);
extern void rt_socket_statistics(Stats *);

/* Copies the statistics of the network to out, under the lock. Only number 0 has any: returns 4 for another. */
s32 net_session_get_statistics(s32 which, Stats *out) {
    Stats now;
    s32 err = net_session_lock();
    s32 result;
    s32 ret;

    if (err != 0) {
        ret = err;
    } else {
        if (which == 0) {
            result = 0;
            rt_socket_statistics(&now);
        out->f0 = now.f0;
        out->f4 = now.f4;
        out->f8 = now.f8;
        out->fC = now.fC;
        out->f10 = now.f10;
        out->f14 = now.f14;
        out->f18 = now.f18;
        out->f1C = now.f1C;
        out->f20 = now.f20;
        out->f24 = now.f24;
        out->f28 = now.f28;
        out->f2C = now.f2C;
        out->f30 = now.f30;
        out->f34 = now.f34;
        } else {
            result = 4;
        }
        net_session_unlock();
        ret = result;
    }
    return ret;
}
