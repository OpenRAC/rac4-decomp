/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004F3830). */
typedef struct {
    s32 object;
    s16 critical;
    s16 f6;
    s32 value;
    s32 pad_c;
    long f10;
    s32 f18;
    s32 f1c;
} X509Extension;

extern s32 obj_nid2obj(s32);

/* Allocates an empty certificate extension with a new object id and an empty OCTET STRING value.
   Returns it, or null on failure. */
X509Extension *X509_EXTENSION_new(void) {
    X509Extension *extension = (X509Extension *)crypto_malloc(32);
    if (extension == 0) {
        s32 err[12];
        err[11] = 0x56;
        ERR_put_error(13, 208, 33, 0, 0);
        return 0;
    }
    extension->object = obj_nid2obj(0);
    extension->value = ASN1_STRING_type_new(4);
    if (extension->value == 0) {
        return 0;
    }
    extension->critical = 0;
    extension->f6 = 0;
    extension->f10 = 0;
    extension->f18 = 0;
    extension->f1c = 0;
    return extension;
}
