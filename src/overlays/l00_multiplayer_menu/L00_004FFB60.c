/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C3D60 (L39); names from relocations vs retail. */
#include "common.h"


/* OpenSSL's SSL_write: shutdown & SSL_SENT_SHUTDOWN -> rwstate = SSL_NOTHING, SSLerr, method->ssl_write */
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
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

s32 func_L00_004FFB60(S_004C3D60 *s, const void *buf, s32 num) {
    if (s->shutdown & 1) {
        s->rwstate = 1;
        func_L00_004F84C8(0x14, 0xD1, 0xCF, 0, 0);
        return -1;
    }
    return s->method->ssl_write(s, buf, num);
}
