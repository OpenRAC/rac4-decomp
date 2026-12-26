/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_005059C0 (src/levels/39_multiplayer_menu/L39_005051E0.c, GPL-3.0), the same code in both games. */

extern void libc_memset(void *, s32, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);
extern void crypto_free(void *);
typedef struct {
    s32 f0;
    void *attributes;
    void *method;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} RsaObject;
extern void *crypto_attrs_new(void);
extern s32 crypto_random_get_method(void);
extern void crypto_attrs_set(void *, s32, s32, s32, s32, s32, s32);
extern void crypto_attrs_free(void *);
/* Creates a 0x1C byte object for the given method with a new attribute collection, a random
   method and default attributes. Returns null and records an error on failure. */
RsaObject *rsa_new_from_method(void *method) {
    RsaObject *object;
    RsaObject *ret = 0;
    if (method == 0) {
        ERR_put_error(4, 0x6B, 0xE, 0, 0);
        return 0;
    }
    object = crypto_malloc(0x1C);
    if (object == 0) {
        ERR_put_error(4, 0x6B, 0x21, 0, 0);
        return 0;
    }
    libc_memset(object, 0, 0x1C);
    object->method = method;
    object->f10 = 1;
    object->fC = 0;
    object->f18 = 0;
    object->attributes = crypto_attrs_new();
    if (object->attributes != 0) {
        object->f10 = 1;
        crypto_attrs_set(object->attributes, 1, 2, 0, crypto_random_get_method(), 0, 0);
        crypto_attrs_set(object->attributes, 1, 3, 0, 0, 0, 0);
        ret = object;
        object = 0;
    }
    if (object != 0) {
        if (object->attributes != 0) {
            crypto_attrs_free(object->attributes);
        }
        crypto_free(object);
    }
    return ret;
}
