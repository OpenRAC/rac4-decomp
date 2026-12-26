/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004EB798). */
typedef struct {
    s32 type;
} EvpPkey;

extern EvpPkey *ssl_dispatch_public_key(void *);
extern s32 ssl_dispatch_signature_type(void *);

/* OpenSSL's ssl_cert_type(X509 *x, EVP_PKEY *pkey) */
s32 ssl_cert_type(void *x, EvpPkey *pkey) {
    EvpPkey *pk;
    s32 ret = -1;
    s32 i, j;

    if (pkey == 0) {
        pk = ssl_dispatch_public_key(x);
    } else {
        pk = pkey;
    }
    if (pk != 0) {
        i = pk->type;
        if (i == 6) {
            ret = 0;
        } else if (i == 0x74) {
            ret = 2;
        } else if (i == 0x1C) {
            if (x == 0) {
                ret = 4;
            } else {
                j = ssl_dispatch_signature_type(x);
                if (j == 6) {
                    ret = 3;
                } else if (j == 0x74) {
                    ret = 4;
                } else {
                    ret = -1;
                }
            }
        } else {
            ret = -1;
        }
    }
    return ret;
}
