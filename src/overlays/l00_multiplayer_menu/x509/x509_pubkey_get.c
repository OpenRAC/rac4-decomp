/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void *func_0053D468(s32, s32, void *, s64);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 obj_obj2nid(s32 arg0);
extern void evp_pkey_free(s32 object);
extern void *d2i_dsa_params(void *arg0, void *arg1, s64 arg2);

/* Returns the key object of a public key record, decoding and caching it on first use; a key of
   type 0x74 also gets its parameters from the algorithm. Returns null on error. */
s32 *X509_PUBKEY_get(s32 *public_key) {
    s32 cursor;
    s32 *pkey;
    s32 *algorithm;
    u32 *key_bits;
    s32 type;
    s64 key_length;
    s32 c;

    pkey = 0;
    if (public_key != 0) {
        if (public_key[2] != 0) return (s32 *)public_key[2];
        if (public_key[1] != 0) {
            type = obj_obj2nid(*(s32 *)public_key[0]);
            key_bits = (u32 *)public_key[1];
            key_length = key_bits[0];
            cursor = key_bits[2];
            pkey = (s32 *)func_0053D468(type, 0, &cursor, key_length);
            if (pkey == 0) {
                ERR_put_error(0xB, 0xD1, 0x98, 0, 0);
            } else {
                pkey[4] = 0;
                algorithm = (s32 *)public_key[0];
                if (pkey[0] == 0x74) {
                    c = *(s32 *)algorithm[1];
                    if (c == 0x10) {
                        *(s32 *)(pkey[3] + 8) = 0;
                        cursor = ((s32 *)((s32 *)algorithm[1])[1])[2];
                        if (d2i_dsa_params(pkey + 3, &cursor, ((u32 *)((s32 *)algorithm[1])[1])[0]) == 0) goto fail;
                    }
                    pkey[4] = 1;
                }
                public_key[2] = (s32)pkey;
                return pkey;
            }
        }
    }
fail:
    if (pkey != 0) evp_pkey_free((s32)pkey);
    return 0;
}
