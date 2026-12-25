/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef s32 (*Fn0)(s32, char *, s32, s32, s32, s32);

typedef struct {
    s32 unk0;
    char pad4[0x18];
    Fn0 verify;
    s32 pkey_types[4];
} EvpMd;

typedef struct {
    s32 unk0;
    char pad4[8];
    s32 unkC;
} EvpPkey;

extern void ERR_put_error(int, int, int, int, int);
extern void evp_digest_final(s32 arg0, char *arg1, s32 *arg2);
extern s32 evp_md_ctx_new(void);
extern void func_L00_0051A7B8(s32);
extern s32 EVP_MD_CTX_copy(s32 arg0, EvpMd **arg1);

/* Finishes a copy of the digest and verifies the signature with the key. Returns the verify
   result, or -1 with an error. */
s32 evp_verify_final(EvpMd **ctx, s32 signature, s32 sig_len, EvpPkey *pkey) {
    char digest[0x20];
    s32 digest_len;
    s32 i;
    s32 type_ok;
    s32 ctx_copy;
    EvpMd *md;

    type_ok = 0;
    ctx_copy = 0;
    md = *ctx;
    for (i = 0; i < 4 && md->pkey_types[i] != 0; i++) {
        if (pkey->unk0 == md->pkey_types[i]) {
            type_ok = 1;
            break;
        }
    }
    if (type_ok == 0) {
        ERR_put_error(6, 0x7B, 0x7A, 0, 0);
    } else {
        ctx_copy = evp_md_ctx_new();
        if (ctx_copy == 0) return -1;
        if (EVP_MD_CTX_copy(ctx_copy, ctx) != 0) {
            evp_digest_final(ctx_copy, digest, &digest_len);
            if ((*ctx)->verify != 0) {
                func_L00_0051A7B8(ctx_copy);
                return (*ctx)->verify((*ctx)->unk0, digest, digest_len, signature, sig_len, pkey->unkC);
            }
            ERR_put_error(6, 0x7B, 0x77, 0, 0);
        }
    }
    if (ctx_copy != 0) {
        func_L00_0051A7B8(ctx_copy);
    }
    return -1;
}
