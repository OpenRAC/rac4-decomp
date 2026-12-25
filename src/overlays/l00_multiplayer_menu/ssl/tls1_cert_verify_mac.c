/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

extern void evp_digest_final(void *arg0, s32 arg1, s32 *arg2);
extern s32 EVP_MD_CTX_copy(s32 arg0, void *arg1);

/* Finishes a copy of the given handshake hash into out and returns the digest length, or 0 if
   the copy fails. */
s32 tls1_cert_verify_mac(u8 *ssl, void *hash, s32 arg2) {
    s32 length[4];

    if (EVP_MD_CTX_copy(*(s32 *)(ssl + 0x128), hash) == 0) {
        return 0;
    }
    evp_digest_final(*(void **)(ssl + 0x128), arg2, length);
    return length[0];
}
