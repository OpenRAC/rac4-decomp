/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004E18B8). */
extern void *pem_cipher_info_get_cipher(void *);
extern s32 PEM_def_callback(char *, s32, s32);
extern void *evp_md5(void);
extern u8 *pem_cipher_info_get_iv(void *);
extern s32 EVP_BytesToKey(void *, void *, u8 *, u8 *, s32, s32, u8 *, u8 *);
extern s32 evp_decrypt_init(void *, void *, u8 *, u8 *);
extern void evp_decrypt_update(void *, u8 *, s32 *, u8 *, s32);
extern s32 evp_decrypt_final(void *, u8 *, s32 *);
extern void evp_cipher_ctx_cleanup(void *);
extern void *libc_memset(void *, s32, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* OpenSSL PEM_do_header, on an EVP_CIPHER_CTX */
s32 PEM_do_header(void *ctx, u8 *data, long *plen, s32 (*callback)(char *, s32, s32)) {
    s32 i, j, o, klen;
    long len;
    u8 key[32];
    char buf[1024];

    len = *plen;
    if (pem_cipher_info_get_cipher(ctx) == 0) {
        return 1;
    }
    if (callback == 0) {
        klen = PEM_def_callback(buf, 1024, 0);
    } else {
        klen = callback(buf, 1024, 0);
    }
    if (klen <= 0) {
        ERR_put_error(9, 0x6A, 0x68, 0, 0);
        return 0;
    }
    if (!EVP_BytesToKey(pem_cipher_info_get_cipher(ctx), evp_md5(), pem_cipher_info_get_iv(ctx), (u8 *)buf,
                           klen, 1, key, 0)) {
        return 0;
    }
    j = (s32)len;
    if (!evp_decrypt_init(ctx, 0, key, 0)) {
        return 0;
    }
    evp_decrypt_update(ctx, data, &i, data, j);
    o = evp_decrypt_final(ctx, &data[i], &j);
    evp_cipher_ctx_cleanup(ctx);
    libc_memset(buf, 0, sizeof(buf));
    libc_memset(key, 0, sizeof(key));
    j += i;
    if (!o) {
        ERR_put_error(9, 0x6A, 0x65, 0, 0);
        return 0;
    }
    *plen = j;
    return 1;
}
