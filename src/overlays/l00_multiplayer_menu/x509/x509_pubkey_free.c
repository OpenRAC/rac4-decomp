/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct X509Pubkey X509Pubkey;
struct X509Pubkey {
    s32 algorithm;
    s32 public_key_bits;
    s32 pkey;
};

s32 func_004FAD28(void *);
s32 func_005362F8(s32);
s32 func_00542440(s32);
s32 evp_pkey_free(s32);

/* Frees a public key record: its algorithm, key bits, cached key object and the struct; a null
   pointer is ignored. */
void X509_PUBKEY_free(X509Pubkey *public_key) {
    s32 pkey;

    if (public_key != NULL) {
        func_00542440(public_key->algorithm);
        func_005362F8(public_key->public_key_bits);
        pkey = public_key->pkey;
        if (pkey != 0) {
            evp_pkey_free(pkey);
        }
        func_004FAD28(public_key);
    }
}
