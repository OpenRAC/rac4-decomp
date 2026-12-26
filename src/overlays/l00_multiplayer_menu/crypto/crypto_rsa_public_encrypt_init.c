/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern s32 crypto_random_get_method(void);
extern s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32);
extern s32 crypto_attrs_find(s32, s32, s32, s32 *, s32 **, s32);
extern s32 rsa_builtin_method(void);
extern s32 crypto_method_init(void *, s32, s32, s32, s32);

/* Binds the random generator to params and initializes the RSA method for the operation. Returns
   0, or an error for missing or unsupported key data. */
s32 crypto_rsa_public_encrypt_init(void *operation, s32 params) {
    s32 index;
    s32 *attribute;
    s32 status;

    index = 0;
    if (params == 0) {
        return 0x2721;
    }
    if (*(void **)((char *)operation + 0x1C) == 0) {
        return 0x2722;
    }
    status = crypto_attrs_set(params, 1, 2, 0, crypto_random_get_method(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = crypto_attrs_find(params, 0x10, 0x1001, &index, &attribute, 0);
    if (status != 0) {
        return status;
    }
    if (attribute == 0) {
        return 0x2718;
    }
    if (attribute[4] == 1) {
        return crypto_method_init(*(void **)((char *)operation + 0x1C), rsa_builtin_method(), params, 0, 0);
    }
    return 0x271B;
}
