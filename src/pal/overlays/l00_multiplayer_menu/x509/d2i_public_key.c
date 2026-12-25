/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_00501658. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 type;
    s32 sourceType;
    s32 f08;
    void *payload;
} PalDecodedRecord;

extern PalDecodedRecord *func_L00_0051D3B0(void);
extern s32 evp_pkey_type(s32);
extern void evp_pkey_free(PalDecodedRecord *);
extern void *d2i_RSAPublicKey(void **, u8 **, s64);
extern void *d2i_dsa_public_key(void **, u8 **, s64);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);

/* Decodes a public key of the given type (6 is RSA, 0x74 is DSA) from DER into a new or given
   key object; returns null on failure. */
PalDecodedRecord *d2i_public_key(s32 key_type, PalDecodedRecord **output, u8 **input, s64 length)
{
    PalDecodedRecord *key;
    void *payload;

    if (output != NULL && *output != NULL) {
        key = *output;
    } else {
        key = func_L00_0051D3B0();
        if (key == NULL) {
            func_L00_004F89C8(0xD, 0x9C, 0x806, 0, 0);
            return NULL;
        }
    }
    key->sourceType = key_type;
    key->type = evp_pkey_type(key_type);
    switch (key->type) {
    case 6:
        payload = d2i_RSAPublicKey(NULL, input, length);
        key->payload = payload;
        break;
    case 0x74:
        payload = d2i_dsa_public_key(NULL, input, length);
        key->payload = payload;
        break;
    default:
        func_L00_004F89C8(0xD, 0x9C, 0x8F, 0, 0);
        goto failed;
    }
    if (payload == NULL) {
        func_L00_004F89C8(0xD, 0x9C, 0x80D, 0, 0);
        goto failed;
    }
    if (output != NULL) {
        *output = key;
    }
    return key;

failed:
    if (output == NULL || *output != key) {
        evp_pkey_free(key);
    }
    return NULL;
}
