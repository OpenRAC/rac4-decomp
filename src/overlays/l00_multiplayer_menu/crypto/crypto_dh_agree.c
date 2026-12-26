/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x1C];
    void *context;
} DhOperation;

extern s32 func_0051ED70(void *arg0, u8 *arg1, u32 *arg2, u32 arg3, s32 arg4, u32 arg5, s32 arg6);
extern s32 crypto_method_query(void *arg0, s32 arg1, s32 arg2, u32 *arg3);

/* Computes the DH shared secret into out and left-pads it with zeros to the prime size, which
   must equal want. Returns 0 or a library error. */
s32 crypto_dh_agree(DhOperation *operation, s32 peer_key, u32 length, u8 *out, u32 *out_len) {
    u32 prime_size;
    u32 secret_len;
    s32 diff;
    s32 i;
    s32 j;
    s32 result;

    if (operation->context == 0) {
        result = 0x2722;
    } else if ((result = crypto_method_query(operation->context, 0x103, 0, &prime_size)) == 0) {
        result = 0x2711;
        if (prime_size == length) {
            if ((result = func_0051ED70(operation->context, out, out_len, length, peer_key, length, 0)) != 0) {
                result = 0x2711;
            } else {
                secret_len = *out_len;
                if (secret_len < prime_size) {
                    diff = length - secret_len;
                    i = length - 1;
                    j = secret_len - 1;
                    for (; i >= diff; i--, j--) {
                        out[i] = out[j];
                    }
                    for (; i >= 0; i--) {
                        out[i] = 0;
                    }
                    *out_len = length;
                } else {
                    result = (prime_size < secret_len) ? 0x2711 : 0;
                }
            }
        }
    }
    return result;
}
