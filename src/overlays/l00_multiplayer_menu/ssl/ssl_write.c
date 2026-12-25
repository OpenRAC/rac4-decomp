/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C3D60 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


/* OpenSSL's SSL_write: shutdown & SSL_SENT_SHUTDOWN -> rwstate = SSL_NOTHING, SSLerr, method->ssl_write */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
typedef struct S_004C3D60 S_004C3D60;
typedef struct V_004C3D60 {
    char _p0[0x20];
    s32 (*ssl_write)(S_004C3D60 *s, const void *buf, s32 num);
} V_004C3D60;
struct S_004C3D60 {
    char _p0[0x8];
    V_004C3D60 *method;
    char _pC[0x18 - 0xC];
    s32 rwstate;
    char _p1C[0x2C - 0x1C];
    s32 shutdown;
};

/* Writes through the method's write slot. After a close_notify has been sent it reports an error
   and returns -1. */
s32 SSL_write(S_004C3D60 *ssl, const void *buf, s32 num) {
    if (ssl->shutdown & 1) {
        ssl->rwstate = 1;
        ERR_put_error(0x14, 0xD1, 0xCF, 0, 0);
        return -1;
    }
    return ssl->method->ssl_write(ssl, buf, num);
}
