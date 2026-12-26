/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_memcmp();
extern s32 evp_pkey_base_id(s32 *arg0);
extern s32 rsa_get_param(void *arg0, s32 arg1, s32 *arg2, s32 *arg3);
extern s32 x509_get_pubkey();
extern s32 bn_cmp(void *, s32);

/* Returns 1 if the private key matches the certificate's public key: RSA keys by modulus and
   exponent, DSA keys by public value. Other types give 0. */
s32 X509_check_private_key(s32 *cert, s32 *key) {
    s32 ret = 0;
    s32 r;
    s32 a;
    s32 b;
    s32 fields[4];
    s32 *public_key = (s32 *)x509_get_pubkey(cert);
    s32 kind = evp_pkey_base_id(public_key);

    if (kind == evp_pkey_base_id(key)) {
        switch (kind) {
        case 0x1C:
            goto end;
        case 6:
            if (rsa_get_param((void *)public_key[3], 0x10, &fields[0], &fields[1])) goto end;
            if (rsa_get_param((void *)key[3], 0x10, &fields[2], &fields[3])) goto end;
            if (fields[1] != fields[3]) goto end;
            b = fields[2];
            a = fields[0];
            if (libc_memcmp(a, b, fields[1])) goto end;
            if (rsa_get_param((void *)public_key[3], 0x11, &fields[0], &fields[1])) goto end;
            if (rsa_get_param((void *)key[3], 0x11, &fields[2], &fields[3])) goto end;
            if (fields[1] != fields[3]) goto end;
            b = fields[2];
            a = fields[0];
            r = libc_memcmp(a, b, fields[1]);
            break;
        case 0x74:
            r = bn_cmp((void *)*(s32 *)((u8 *)public_key[3] + 0x18), *(s32 *)((u8 *)key[3] + 0x18));
            break;
        default:
            goto end;
        }
        if (r == 0) {
            ret = 1;
            r = 1;
        }
    }
end:
    return ret;
}
