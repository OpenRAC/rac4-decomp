/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct Ssl3State {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0x100 - 0x1C];
    s32 f100;
} Ssl3State;

typedef struct Peer {
    u8 pad0[0x54];
    Ssl3State *f54;
} Peer;

typedef struct Conn {
    u8 pad0[0x4];
    void *f4;
} Conn;

typedef struct SslConnection {
    u8 pad0[0x8];
    Peer *f8;
    u8 padC[0x3C - 0xC];
    Conn *f3C;
    u8 pad40[0x54 - 0x40];
    Ssl3State *f54;
} SslConnection;

extern s32 libc_memcmp(void *, void *, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void ssl3_send_alert(SslConnection *, s32, s32);
extern s64 ssl3_get_message(SslConnection *, s32, s32, s32, u64, s32 *);

/* Reads the peer's Finished message and checks it against the expected hash, sending an alert on
   a mismatch. Returns 1 on success. */
s32 ssl3_get_finished(SslConnection *ssl, s32 state_a, s32 state_b) {
    s32 ok;
    s64 r;
    s32 alert;
    s32 len;
    void *data;

    r = ssl3_get_message(ssl, state_a, state_b, 0x14, 0x40, &ok);
    if (ok == 0) {
        return r;
    }
    if (ssl->f54->f100 == 0) {
        alert = 10;
        ERR_put_error(0x14, 0x8C, 0x9A, 0, 0);
    } else {
        ssl->f54->f100 = 0;
        len = ssl->f8->f54->f18;
        data = ssl->f3C->f4;
        if (len != r) {
            alert = 0x32;
            ERR_put_error(0x14, 0x8C, 0x6F, 0, 0);
        } else {
            if (libc_memcmp(data, (u8 *)ssl->f54 + 0x128, len) == 0) {
                return 1;
            }
            alert = 0x33;
            ERR_put_error(0x14, 0x8C, 0x95, 0, 0);
        }
    }
    ssl3_send_alert(ssl, 2, alert);
    return -1;
}
