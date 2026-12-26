/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_004F8220(s32);
extern void ssl_dispatch_key_retain(s32);
extern s32 d2i_X509_PUBKEY(s32, s32, s32);
extern void X509_PUBKEY_free(s32);
extern s32 X509_PUBKEY_get(s32);

/* Decodes a public key from the input, replaces the key held in out with it and returns it, or
   null on failure. */
s32 d2i_pubkey(s32 unused0, s32 *key_out, s32 cursor, s32 length) {
    s32 encoded;
    s32 key;

    encoded = d2i_X509_PUBKEY(0, cursor, length);
    if (encoded == 0) {
        return 0;
    }
    key = X509_PUBKEY_get(encoded);
    if (key_out != 0 && key != 0) {
        if (*key_out != 0) {
            func_004F8220(*key_out);
        }
        *key_out = key;
        ssl_dispatch_key_retain(key);
    }
    X509_PUBKEY_free(encoded);
    return key;
}
