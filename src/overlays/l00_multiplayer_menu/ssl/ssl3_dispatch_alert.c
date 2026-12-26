/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004CA000 */

typedef void (*Type4)();
typedef struct Ssl3State {
    char p0[0x10C];
    s32 alert_dispatch;
    s8 alert_level;
    s8 alert_description;
} Ssl3State;
typedef struct SslContext {
    char p0[0x7C];
    Type4 f7C;
    Type4 f80;
    s32 f84;
} SslContext;
typedef struct Ssl {
    char p0[0x10];
    s32 f10;
    char p14[4];
    s32 f18;
    char p1C[0x38];
    Ssl3State *f54;
    char p58[0x68];
    Type4 fC0;
    Type4 fC4;
    s32 fC8;
    char pCC[0x10];
    SslContext *fDC;
    s32 fE0;
} Ssl;
extern s32 ssl3_write_record(void *, s32, s32, s32);
extern s64 bio_ctrl(s32, s32, s32, s32);
extern s32 func_004F7260(s32);

/* Writes the queued two-byte alert record. On success it flushes a fatal alert and notifies the
   info and alert callbacks; otherwise the alert stays pending. */
s32 ssl3_dispatch_alert(void *ssl_ptr) {
    Ssl *ssl = ssl_ptr;
    s32 ret;
    Type4 callback;
    s32 callback_arg = 0;

    ssl->f54->alert_dispatch = 0;
    ret = ssl3_write_record(ssl_ptr, 0x15, (s32)&ssl->f54->alert_level, 2);
    if (ret <= 0) {
        ssl->f54->alert_dispatch = 1;
    } else {
        if (ssl->f54->alert_level == 2) {
            bio_ctrl(ssl->f10, 0xB, 0, 0);
        }
        if (ssl->fE0 != 0) {
            ssl->f18 = 2;
            if ((s32)bio_ctrl(ssl->f10, 0xB, 0, 0) < 0) {
                if (func_004F7260(ssl->f10) != 0) {
                    ssl->f54->alert_dispatch = 1;
                }
                return -1;
            }
            ssl->f18 = 1;
        }
        if (ssl->fC0 != 0) {
            callback = ssl->fC0;
        } else {
            callback = ssl->fDC->f7C;
        }
        if (callback != 0) {
            callback(ssl, 0x4008, (ssl->f54->alert_level << 8) | ssl->f54->alert_description);
        }
        callback = 0;
        if (ssl->fC4 != 0) {
            callback = ssl->fC4;
            callback_arg = ssl->fC8;
        } else if (ssl->fDC->f80 != 0) {
            callback_arg = ssl->fDC->f84;
            callback = ssl->fDC->f80;
        }
        if (callback != 0) {
            callback(ssl, 0x4008, (ssl->f54->alert_level << 8) | ssl->f54->alert_description, callback_arg);
        }
    }
    return ret;
}
