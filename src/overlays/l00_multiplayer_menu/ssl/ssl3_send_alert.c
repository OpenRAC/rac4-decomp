/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C9F50). */
extern void ssl_ctx_remove_session(void *, void *);
extern s32 ssl3_dispatch_alert(void *);

typedef struct SslEncryptionMethod {
    u8 pad0[0x50];
    s32 (*f50)(s32);
} SslEncryptionMethod;

typedef struct Type3 {
    u8 pad0[0x54];
    SslEncryptionMethod *f54;
} Type3;

typedef struct Ssl3State {
    u8 pad0[0xA4];
    s32 fA4;
    u8 padA8[0x10C - 0xA8];
    s32 alert_dispatch;
    u8 alert_level;
    u8 alert_description;
} Ssl3State;

typedef struct SslConnection {
    u8 pad0[8];
    Type3 *f8;
    u8 padC[0x54 - 0xC];
    Ssl3State *f54;
    u8 pad58[0xB0 - 0x58];
    void *fB0;
    u8 padB4[0xDC - 0xB4];
    void *fDC;
} SslConnection;

/* Translates an alert code for the protocol version and queues it at the given level, removing
   the session on a fatal one. Sends it at once if the write buffer is empty, else returns -1. */
s32 ssl3_send_alert(void *connection, s32 level, s32 description) {
    SslConnection *ssl = connection;
    s32 code = ssl->f8->f54->f50(description);
    if (code < 0) {
        return 1;
    }
    if (level == 2 && ssl->fB0 != 0) {
        ssl_ctx_remove_session(ssl->fDC, ssl->fB0);
    }
    ssl->f54->alert_dispatch = 1;
    ssl->f54->alert_level = level;
    ssl->f54->alert_description = code;
    if (ssl->f54->fA4 == 0) {
        return ssl3_dispatch_alert(ssl);
    }
    return -1;
}
