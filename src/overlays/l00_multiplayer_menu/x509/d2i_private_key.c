/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct EvpPkey EvpPkey;
struct EvpPkey {
    s32 type;
    s32 save_type;
    s32 f8;
    s32 key;
};

void ERR_put_error(s32, s32, s32, s32, s32);
s32 d2i_dsa_private_key(s32, s32, s32);
EvpPkey *func_L00_0051CEB0(void);
s32 evp_pkey_type(s32);
void evp_pkey_free(EvpPkey *);
s32 func_L00_00526868(s32, s32, s32);

/* Decodes an RSA or DSA private key of the given type into a key wrapper, reusing the one in out
   if present. Returns it, or null on error. */
EvpPkey *d2i_private_key(s32 key_type, EvpPkey **out, s32 cursor, s32 length) {
    EvpPkey *pkey;
    s32 base_type;
    s32 decoded;

    if (out != NULL && *out != NULL) {
        pkey = *out;
    } else {
        pkey = func_L00_0051CEB0();
        if (pkey == NULL) {
            ERR_put_error(0xD, 0x9B, 0x806, 0, 0);
            return NULL;
        }
    }
    pkey->save_type = key_type;
    base_type = evp_pkey_type(key_type);
    pkey->type = base_type;
    switch (base_type) {
    case 6:
        decoded = func_L00_00526868(0, cursor, length);
        pkey->key = decoded;
        break;
    case 0x74:
        decoded = d2i_dsa_private_key(0, cursor, length);
        pkey->key = decoded;
        break;
    default:
        ERR_put_error(0xD, 0x9B, 0x8F, 0, 0);
        goto fail;
    }
    if (decoded == 0) {
        ERR_put_error(0xD, 0x9B, 0x80D, 0, 0);
        goto fail;
    }
    if (out != NULL) {
        *out = pkey;
    }
    return pkey;
fail:
    if (out == NULL || *out != pkey) {
        evp_pkey_free(pkey);
    }
    return NULL;
}
