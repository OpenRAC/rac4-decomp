/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"

typedef struct { u8 b[8]; } A8;
typedef struct { A8 f0; s32 f8; NetAddressCompletion fC; NetAddressCompletionContext *f10; } Req;
extern s32 func_01EC2618(s32 *, s32, s32);
extern s32 func_01EC2920(s32, s32);
extern s32 func_01EC2868(s32, A8, s32, NetAddressSocketCompletion, NetAddressSession *);
s32 func_01EBE028(NetAddressSession *c, Req *d) {
    s32 r;
    if (c == 0) {
        return 0xD2F2;
    }
    if (d->fC == 0) {
        return 2;
    }
    if (c->f84 != 0) {
        return 0xD2F4;
    }
    c->fB0 = d->fC;
    c->fB4 = d->f10;
    if (c->f10 == 0) {
        r = func_01EC2618(&c->f10, c->f0, c->f9C);
        if (r != 0) {
            return r;
        }
        r = func_01EC2920(c->f10, c->f74);
        if (r != 0) {
            return r;
        }
    }
    r = func_01EC2868(c->f10, d->f0, d->f8, func_01EC2228, c);
    if (r != 0) {
        return r;
    }
    c->f84 = 1;
    return 0;
}
