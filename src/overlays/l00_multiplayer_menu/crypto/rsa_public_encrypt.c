/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void *rsa_get_method_ctx(void *);
extern s32 func_0051ECA0(void *, s32, s32 *, u32, s32, s32, s32);

/* Public-key encrypts the input with an RSA object. Returns the output length, or 0 on failure;
   padding mode 2 passes option 0x800. */
s32 rsa_public_encrypt(s32 input_len, s32 input, s32 output, void *rsa, s32 padding) {
    s32 result;
    s32 out_len;
    s32 options;
    void *method_ctx;

    options = (padding == 2) ? 0x800 : 0;
    result = 0;
    method_ctx = rsa_get_method_ctx(rsa);
    if (method_ctx != 0) {
        if (func_0051ECA0(method_ctx, output, &out_len, 0xFFFFFFFFU, input, input_len, options) == 0) {
            result = out_len;
        }
    }
    return result;
}
