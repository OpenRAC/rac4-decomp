/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct EvpPkey EvpPkey;
struct EvpPkey {
    s32 type;
    char _p4[0x8];
    s32 key;
};

s32 dsa_method_size(s32);
s32 rsa_size(s32);

/* Returns the signature or modulus size of an RSA or DSA key, or 0 for other types and null. */
s32 evp_pkey_size(EvpPkey *pkey) {
    s32 type;

    if (pkey != NULL) {
        type = pkey->type;
        if (type == 6) {
            return rsa_size(pkey->key);
        }
        if (type == 0x74) {
            return dsa_method_size(pkey->key);
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
