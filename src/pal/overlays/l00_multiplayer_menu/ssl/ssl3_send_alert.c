/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct SslConnection SslConnection;
typedef struct SslEncryptionMethod SslEncryptionMethod;
typedef struct Type3 Type3;
typedef struct Ssl3State Ssl3State;

struct SslEncryptionMethod {
    u8 pad[0x54];
    Type3 *f54;
};

struct Type3 {
    u8 pad[0x50];
    s32 (*f50)(s32);
};

struct Ssl3State {
    u8 pad[0xA4];
    void *fA4;
    u8 padA8[0x64];
    s32 alert_dispatch;
    s8 alert_level;
    s8 alert_description;
};

struct SslConnection {
    u8 pad[0x8];
    SslEncryptionMethod *f8;
    u8 padC[0x48];
    Ssl3State *f54;
    u8 pad58[0x58];
    void *fB0;
    u8 padB4[0x28];
    void *fDC;
};

extern s32 ssl_ctx_remove_session(void *, void *);
extern s32 ssl3_dispatch_alert_pal(SslConnection *);

// Translates a request through a callback and records and dispatches valid results.
s32 ssl3_send_alert(SslConnection *arg0, s32 level, s32 description)
{
    s32 result = arg0->f8->f54->f50(description);

    if (result < 0) {
        return 1;
    }

    if (level == 2 && arg0->fB0 != NULL) {
        ssl_ctx_remove_session(arg0->fDC, arg0->fB0);
    }

    arg0->f54->alert_dispatch = 1;
    arg0->f54->alert_level = level;
    arg0->f54->alert_description = result;

    if (arg0->f54->fA4 == NULL) {
        return ssl3_dispatch_alert_pal(arg0);
    }
    return -1;
}
