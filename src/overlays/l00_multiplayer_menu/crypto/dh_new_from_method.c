/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_005042F8 (src/levels/39_multiplayer_menu/L39_005013E0.c, GPL-3.0), the same code in both games. */

extern void ERR_put_error(s32, s32, s32, s32, s32);
typedef struct DhObject {
    s32 f0;
    s32 attributes;
    s32 method;
    void *method_context;
    s32 f10;
    s32 f14;
} DhObject;
extern void *crypto_malloc(s32);
extern void libc_memset(void *, s32, s32);
extern void *crypto_method_ctx_new(void);
extern s32 crypto_attrs_new(void);
extern s32 crypto_random_get_method(void);
extern s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32);
extern void crypto_method_ctx_free(void *);
extern void crypto_attrs_free(s32);
extern void crypto_free(void *);
/* Allocates a 0x18-byte object bound to a method, creating two helper objects for it; on failure
   frees whatever was made and returns null. */
DhObject *dh_new_from_method(s32 method) {
    DhObject *result = 0;
    DhObject *object;
    if (method == 0) {
        ERR_put_error(5, 0x69, 0xE, 0, 0);
        return 0;
    }
    object = crypto_malloc(0x18);
    if (object == 0) {
        ERR_put_error(5, 0x69, 0x21, 0, 0);
        return 0;
    }
    libc_memset(object, 0, 0x18);
    object->method = method;
    if ((object->method_context = crypto_method_ctx_new()) != 0) {
        if ((object->attributes = crypto_attrs_new()) != 0) {
            object->f10 = 1;
            crypto_attrs_set(object->attributes, 1, 2, 0, crypto_random_get_method(), 0, 0);
            result = object;
            object = 0;
        }
    }
    if (object != 0) {
        if (object->method_context != 0) {
            crypto_method_ctx_free(object->method_context);
        }
        if (object->attributes != 0) {
            crypto_attrs_free(object->attributes);
        }
        crypto_free(object);
    }
    return result;
}
