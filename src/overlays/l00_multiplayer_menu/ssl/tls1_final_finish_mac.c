/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void evp_digest_final(void *arg0, s32 arg1, s32 *arg2);
extern s32 tls1_prf(s32 a0, s32 a1, s32 a2, s32 a3, u8 *a4, s32 a5, u8 *a6, u8 *a7, s32 a8);
extern s32 EVP_MD_CTX_copy(s32 arg0, s32 arg1);

/* Computes the 12-byte TLS Finished value from the label and the two handshake hashes. Returns
   12, or 0 on failure. */
s32 tls1_final_finish_mac(u8 *ssl, s32 hash1, s32 hash2, u8 *label, s32 label_length, u8 *out) {
    u8 buf[0x40];
    u8 scratch[0x10];
    s32 digest_length;
    s32 result;
    u8 *s2;
    u8 *session;
    u8 *v1;

    s2 = buf;
    libc_memcpy(s2, label, label_length);
    s2 = s2 + label_length;
    if (EVP_MD_CTX_copy(*(s32 *)(ssl + 0x128), hash1) == 0) {
        return 0;
    }
    evp_digest_final(*(void **)(ssl + 0x128), (s32)s2, &digest_length);
    s2 = s2 + digest_length;
    if (EVP_MD_CTX_copy(*(s32 *)(ssl + 0x128), hash2) == 0) {
        return 0;
    }
    result = 12;
    evp_digest_final(*(void **)(ssl + 0x128), (s32)s2, &digest_length);
    v1 = *(u8 **)(ssl + 0xDC);
    session = *(u8 **)(ssl + 0xB0);
    s2 = s2 + digest_length;
    if (tls1_prf(*(s32 *)(v1 + 0x104), *(s32 *)(v1 + 0x108), (s32)buf, (s32)(s2 - buf), session + 0x14, *(s32 *)(session + 0x10), out, scratch, result) == 0) {
        result = 0;
    }
    return result;
}
