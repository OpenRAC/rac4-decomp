/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_memset(void *, s32, s32);
extern s32 func_0051A6E8(s32 arg0);
extern s32 func_0051B498();
extern s32 func_0051B4A8();
extern void func_L00_00519490(void *, s32);
extern void evp_digest_update(void *arg0, s32 arg1, u32 arg2);
extern void evp_digest_final(void *arg0, s32 arg1, s32 *arg2);
extern void *evp_md_ctx_new(void);
extern void func_L00_0051A7B8(void *);

/* Derives a key block of the given length from the master secret and both randoms, using the A,
   BB, CCC salt scheme with two digests. */
void ssl3_generate_key_block(u8 *ssl, u8 *key_block, s32 length) {
    u8 salt[16];
    u8 digest[32];
    s32 sp30;
    u8 c;
    s32 salt_len;
    s32 sha_size;
    void *md5_ctx;
    void *sha_ctx;
    s32 md5_size;
    s32 offset;
    s32 i;

    c = 0x41;
    md5_ctx = evp_md_ctx_new();
    salt_len = 0;
    sha_ctx = evp_md_ctx_new();
    func_L00_00519490(md5_ctx, func_0051B498());
    func_L00_00519490(sha_ctx, func_0051B4A8());
    md5_size = func_0051A6E8((s32)md5_ctx);
    sha_size = func_0051A6E8((s32)sha_ctx);
    for (offset = 0; offset < length; offset += md5_size) {
        salt_len++;
        for (i = 0; i < salt_len; i++) {
            salt[i] = c;
        }
        c++;
        func_L00_00519490(sha_ctx, 0);
        evp_digest_update(sha_ctx, salt, salt_len);
        evp_digest_update(sha_ctx, *(u8 **)(ssl + 0xB0) + 0x14, *(u32 *)(*(u8 **)(ssl + 0xB0) + 0x10));
        evp_digest_update(sha_ctx, *(u8 **)(ssl + 0x54) + 0x44, 0x20);
        evp_digest_update(sha_ctx, *(u8 **)(ssl + 0x54) + 0x64, 0x20);
        evp_digest_final(sha_ctx, digest, &sp30);
        func_L00_00519490(md5_ctx, 0);
        evp_digest_update(md5_ctx, *(u8 **)(ssl + 0xB0) + 0x14, *(u32 *)(*(u8 **)(ssl + 0xB0) + 0x10));
        evp_digest_update(md5_ctx, digest, sha_size);
        if (length < offset + md5_size) {
            evp_digest_final(md5_ctx, digest, &sp30);
            libc_memcpy(key_block, digest, length - offset);
        } else {
            evp_digest_final(md5_ctx, key_block, &sp30);
        }
        key_block += md5_size;
    }
    libc_memset(digest, 0, sha_size);
    func_L00_0051A7B8(md5_ctx);
    func_L00_0051A7B8(sha_ctx);
}
