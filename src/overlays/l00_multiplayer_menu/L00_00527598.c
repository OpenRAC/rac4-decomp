/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004EB798). */
typedef struct {
    s32 type;
} Type2;

extern Type2 *func_L00_004F7BE0(void *);
extern s32 func_L00_004F7B08(void *);

/* OpenSSL's ssl_cert_type(X509 *x, EVP_PKEY *pkey) */
s32 func_L00_00527598(void *x, Type2 *pkey) {
    Type2 *pk;
    s32 ret = -1;
    s32 i, j;

    if (pkey == 0) {
        pk = func_L00_004F7BE0(x);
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
                j = func_L00_004F7B08(x);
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
