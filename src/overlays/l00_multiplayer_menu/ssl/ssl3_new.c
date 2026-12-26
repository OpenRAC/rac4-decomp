/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C24C8). */
extern void *crypto_malloc(s32);
extern void libc_memset(void *, s32, s32);
extern s32 evp_md_ctx_new(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);

typedef struct SslConnection SslConnection;
typedef struct {
    s32 f0;
    s32 f4;
    void (*f8)(SslConnection *);
} SslMethod;
struct SslConnection {
    u8 pad0[8];
    SslMethod *vt;
    u8 padC[0x48];
    u8 *s3;
};

/* Allocates and clears the SSLv3 state (0x198 bytes) with its two handshake digest contexts,
   then runs the method's clear slot. Returns 1, or 0 after reporting an allocation error. */
s32 ssl3_new(SslConnection *ssl) {
    u8 *s3 = crypto_malloc(0x198);

    if (s3 == 0 || (libc_memset(s3, 0, 0x198), (*(s32 *)(s3 + 0xF8) = evp_md_ctx_new()) == 0)) {
        ERR_put_error(0x14, 0x93, 0x21, 0, 0);
        return 0;
    }
    do {
        if ((*(s32 *)(s3 + 0xFC) = evp_md_ctx_new()) != 0) {
            ssl->s3 = s3;
            ssl->vt->f8(ssl);
            return 1;
        }
        ERR_put_error(0x14, 0x93, 0x21, 0, 0);
        return 0;
    } while (0);
}
