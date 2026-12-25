/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct H_004FD6B8 { s32 type; s32 pad4[2]; s32 unkC; } H_004FD6B8;
typedef struct O_004FD6B8 { s32 pad0; s32 *unk4; } O_004FD6B8;
extern H_004FD6B8 *ssl_dispatch_public_key(s32);
extern void ERR_put_error(int, int, int, int, int);
extern s32 rsa_public_encrypt(s32, s32, s32, s32, s32);

/* Encrypts key bytes with the RSA public key of the server certificate. Returns the encrypted
   length or -1. */
s32 ssl2_encrypt_key(O_004FD6B8 *cert, s32 length, s32 from, s32 to, s32 padding) {
    s32 result = -1;
    H_004FD6B8 *public_key;

    if (cert == NULL || *cert->unk4 == 0 || (public_key = ssl_dispatch_public_key(*cert->unk4)) == NULL) {
        ERR_put_error(0x14, 0xBC, 0xC0, 0, 0);
        return -1;
    }
    if (public_key->type != 6) {
        ERR_put_error(0x14, 0xBC, 0xD1, 0, 0);
    } else {
        result = rsa_public_encrypt(length, from, to, public_key->unkC, padding);
        if (result < 0) {
            ERR_put_error(0x14, 0xBC, 0x804, 0, 0);
        }
    }
    return result;
}
