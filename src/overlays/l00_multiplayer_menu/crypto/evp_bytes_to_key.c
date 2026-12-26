/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 key_length;
    s32 iv_length;
} EvpCipher;

extern void libc_memset(void *, s32, s32);
extern s32 evp_digest_init(void *ctx, s32 arg1);
extern void evp_digest_update(void *ctx, void *data, u32 len);
extern void evp_digest_final(void *ctx, u8 *out, u32 *outLen);
extern void *evp_md_ctx_new(void);
extern void evp_md_ctx_free(void *ctx);

/* Derives a key and IV from a password and optional 8-byte salt by repeatedly hashing them.
   Returns the key length, or 0 on failure. */
s32 EVP_BytesToKey(EvpCipher *cipher, s32 md, u8 *salt, u8 *data, s32 data_length,
                      s32 iterations, u8 *key, u8 *iv)
{
    void *md_ctx;
    u8 buf[32];
    s32 key_left;
    s32 iv_left;
    s32 pass = 0;
    u32 len = 0;
    u32 i;

    key_left = cipher->key_length;
    iv_left = cipher->iv_length;
    if (data == 0) {
        return key_left;
    }
    md_ctx = evp_md_ctx_new();
    if (md_ctx == 0) {
        return 0;
    }
    for (;;) {
        if (!evp_digest_init(md_ctx, md)) {
            evp_md_ctx_free(md_ctx);
            return 0;
        }
        if (++pass != 1) {
            evp_digest_update(md_ctx, buf, len);
        }
        evp_digest_update(md_ctx, data, data_length);
        if (salt != 0) {
            evp_digest_update(md_ctx, salt, 8);
        }
        evp_digest_final(md_ctx, buf, &len);
        for (i = 1; i < (u32)iterations; i++) {
            evp_digest_init(md_ctx, md);
            evp_digest_update(md_ctx, buf, len);
            evp_digest_final(md_ctx, buf, &len);
        }
        i = 0;
        if (key_left) {
            for (;;) {
                if (key_left == 0) break;
                if (i == len) break;
                if (key != 0) {
                    *key++ = buf[i];
                }
                key_left--;
                i++;
            }
        }
        if (iv_left && i != len) {
            for (;;) {
                if (iv_left == 0) break;
                if (i == len) break;
                if (iv != 0) {
                    *iv++ = buf[i];
                }
                iv_left--;
                i++;
            }
        }
        if (key_left == 0 && iv_left == 0) break;
    }
    evp_md_ctx_free(md_ctx);
    libc_memset(buf, 0, 20);
    return cipher->key_length;
}
