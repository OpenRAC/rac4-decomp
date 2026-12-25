/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void *func_005262A8(void);
extern s32 func_00548240(s32 arg0, s32 arg1, s32 arg2, void *arg3);
extern void rsa_free(void *arg0);
extern s32 items_data_compact(s32, s32);

/* Decodes a public key from the input into the object given by the caller, or a new one, then
   packs its data. Returns the object, or null on failure. */
void *d2i_RSAPublicKey(void **out_key, s32 *input, s32 length)
{
    u8 *key;
    s32 local[2];

    key = 0;
    if (out_key != 0) {
        key = *out_key;
    }
    if (key == 0) {
        key = func_005262A8();
    }
    if (key != 0 && (func_00548240(*(s32 *)(key + 4), *input, length, local) != 0 || items_data_compact(*(s32 *)(key + 4), 0) != 0)) {
        if (out_key == 0 || key != *out_key) {
            rsa_free(key);
        }
        key = 0;
    }
    if (out_key != 0 && key != 0) {
        *out_key = key;
    }
    return key;
}
