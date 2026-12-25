/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_L00_00519490(void *, s32);
extern void evp_digest_update(void *arg0, s32 arg1, u32 arg2);
extern void evp_digest_final(void *arg0, s32 arg1, s32 *arg2);
extern s32 evp_cipher_ctx_key_length(void *arg0);

/* Computes the SSL 2 record MAC into out: a digest of the secret, the record data and the 4-byte
   big-endian sequence number. */
void ssl2_mac(u8 *ssl, s32 out, s32 send) {
    u8 seq[4];
    void *md_ctx;
    s32 s2, s3, s4;
    u64 sequence;

    if (send != 0) {
        md_ctx = *(void **)(ssl + 0x78);
        sequence = *(u64 *)(*(u8 **)(ssl + 0x50) + 0xE0);
        s2 = *(s32 *)(*(u8 **)(ssl + 0x50) + 0x68);
        s3 = *(s32 *)(*(u8 **)(ssl + 0x50) + 0x50);
        s4 = *(s32 *)(*(u8 **)(ssl + 0x50) + 0x58);
    } else {
        md_ctx = *(void **)(ssl + 0x6C);
        sequence = *(u64 *)(*(u8 **)(ssl + 0x50) + 0xD8);
        s2 = *(s32 *)(*(u8 **)(ssl + 0x50) + 0x64);
        s3 = *(s32 *)(*(u8 **)(ssl + 0x50) + 0x48);
        s4 = *(s32 *)(*(u8 **)(ssl + 0x50) + 0x54);
    }
    seq[0] = (u8)((sequence >> 24) & 0xFF);
    seq[1] = (u8)((sequence >> 16) & 0xFF);
    seq[2] = (u8)((sequence >> 8) & 0xFF);
    seq[3] = (u8)(sequence & 0xFF);
    func_L00_00519490(md_ctx, 0);
    evp_digest_update(md_ctx, s2, evp_cipher_ctx_key_length(*(void **)(ssl + 0x70)));
    evp_digest_update(md_ctx, s4, s3);
    evp_digest_update(md_ctx, (s32)seq, 4);
    evp_digest_final(md_ctx, out, 0);
}
