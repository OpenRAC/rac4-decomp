/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct EvpMd {
    s32 unk0;
    char pad4[0x14];
    s32 (*sign)(s32, char *, s32, s32, s32 *, s32);
    char pad1C[4];
    s32 pkey_types[4];
} EvpMd;

typedef struct EvpPkey {
    s32 unk0;
    char pad4[8];
    s32 unkC;
} EvpPkey;

extern void ERR_put_error(int, int, int, int, int);
extern void evp_digest_final(s32 arg0, char *arg1, s32 *arg2);
extern s32 evp_md_ctx_new(void);
extern void func_L00_0051A7B8(s32);
extern s32 EVP_MD_CTX_copy(s32 arg0, EvpMd **arg1);

/* Finishes a copy of the digest and signs it with the key if the key type is accepted by the
   digest. Returns the sign result, or 0 with an error. */
s32 evp_sign_final(EvpMd **ctx, s32 signature, s32 *sig_len, EvpPkey *pkey) {
    char digest[0x20];
    s32 digest_len;
    s32 ctx_copy;
    s32 type_ok;
    s32 i;
    EvpMd *md;

    type_ok = 0;
    *sig_len = 0;
    ctx_copy = evp_md_ctx_new();
    if (ctx_copy == 0) {
        return 0;
    }
    EVP_MD_CTX_copy(ctx_copy, ctx);
    evp_digest_final(ctx_copy, digest, &digest_len);
    md = *ctx;
    for (i = 0; i < 4 && md->pkey_types[i] != 0; i++) {
        if (pkey->unk0 == md->pkey_types[i]) {
            type_ok = 1;
            break;
        }
    }
    if (type_ok == 0) {
        ERR_put_error(6, 0x7A, 0x7A, 0, 0);
    } else if (md->sign != 0) {
        func_L00_0051A7B8(ctx_copy);
        return (*ctx)->sign((*ctx)->unk0, digest, digest_len, signature, sig_len, pkey->unkC);
    } else {
        ERR_put_error(6, 0x7A, 0x76, 0, 0);
    }
    if (ctx_copy != 0) {
        func_L00_0051A7B8(ctx_copy);
    }
    return 0;
}
