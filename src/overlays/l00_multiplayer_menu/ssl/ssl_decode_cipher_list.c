/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C4270). */
typedef struct {
    char _p0[0x38];
    void *(*get_cipher_by_bytes)(u8 *);
    s32 (*put_cipher_by_bytes)(void *, void *);
} Type2;
typedef struct {
    char _p0[8];
    Type2 *method;
} Type3;
extern void ERR_put_error(s32, s32, s32, void *, s32);
extern void *sk_new(void *);
extern void sk_zero(void *);
extern s32 sk_push(void *, void *);
extern void sk_free(void *);

/* Decodes a wire-format cipher list into a stack of ciphers, reusing the caller's stack if
   given. Returns the stack, or null on a bad length or allocation error. */
void *ssl_decode_cipher_list(Type3 *ssl, u8 *data, s32 len, void **list) {
    s32 entry_size, offset;
    void *stack;
    void *cipher;

    entry_size = ssl->method->put_cipher_by_bytes(0, 0);
    if (len % entry_size != 0) {
        ERR_put_error(0x14, 0xA2, 0x97, 0, 0);
        return 0;
    }
    if (list == 0 || *list == 0) {
        stack = sk_new(0);
    } else {
        stack = *list;
        sk_zero(stack);
    }
    for (offset = 0; offset < len; offset += entry_size) {
        cipher = ssl->method->get_cipher_by_bytes(data);
        data += entry_size;
        if (cipher != 0 && sk_push(stack, cipher) == 0) {
            ERR_put_error(0x14, 0xA2, 0x21, 0, 0);
            if (list != 0 && *list != 0) {
                goto fail;
            }
            goto err;
        }
    }
    if (list != 0) {
        *list = stack;
    }
    return stack;
err:
    sk_free(stack);
fail:
    return 0;
}
