/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void *func_005262A8(void);
extern void rsa_free(void *);
extern s32 pem_like_decode_default(s32, s32, s32, void *);
extern s32 items_data_compact(s32, s32);
/* Decodes a DER-encoded RSA private key into the object given or a new one, and returns it, or
   null on failure. */
void *d2i_rsa_private_key(void **out, s32 *input, s32 length) {
    s32 temp[4];
    void *rsa = 0;
    if (out != 0) rsa = *out;
    if (rsa == 0) rsa = func_005262A8();
    if (rsa != 0) {
        if (pem_like_decode_default(*(s32 *)((u8 *)rsa + 4), *input, length, temp) != 0 ||
            items_data_compact(*(s32 *)((u8 *)rsa + 4), 0) != 0) {
            if (out != 0 && *out == rsa) {
                rsa = 0;
            } else {
                rsa_free(rsa);
                rsa = 0;
            }
        }
    }
    if (rsa != 0 && out != 0) *out = rsa;
    return rsa;
}
