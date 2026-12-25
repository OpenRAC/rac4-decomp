/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void *rsa_get_method_ctx(s32 arg0);
extern s32 crypto_method_query(void *arg0, s32 arg1, s32 arg2, s32 *arg3);
extern void asn1_encode_digest_info(s32 arg0, s32 *arg1, s32 arg2, char *arg3, s32 arg4, s32 arg5);
extern s32 func_00541170(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern char D_004AE4E0[];
extern char D_004AE4F0[];
extern char D_004AE4F8[];
extern char D_004AE500[];
extern char D_004AE510[];

/* Encodes a DigestInfo string for the hash type and signs it with the private key. Returns the
   signature length, or -1 on failure or an unknown type. */
s32 rsa_sign_digest_info(s32 hash_type, s32 digest, s32 digest_len, s32 out, s32 out_len, s32 rsa) {
    s32 size;
    s32 length;
    char *name;
    void *obj;
    s32 result = -1;

    obj = rsa_get_method_ctx(rsa);
    if (obj != 0) {
        if (crypto_method_query(obj, 0x103, 0, &size) == 0) {
        switch (hash_type) {
        case 4:
            name = D_004AE4E0;
            break;
        case 0x29:
            name = D_004AE4F0;
            break;
        case 0x40:
            name = D_004AE4F8;
            break;
        case 3:
            name = D_004AE500;
            break;
        case 0x75:
            name = D_004AE510;
            break;
        default:
            goto end;
        }
        asn1_encode_digest_info(out, &length, 10000, name, digest, digest_len);
        if (func_00541170(obj, out, out_len, size, out, length, 0) == 0) {
            result = size;
        }
        }
    }
end:
    return result;
}
