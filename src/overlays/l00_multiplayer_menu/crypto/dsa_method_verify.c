/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void *func_00517808(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Calls the installed DSA verify function, or returns -1 with an error if there is none. */
s32 dsa_method_verify(s32 type, s32 digest, s32 digest_len, s32 signature, s32 sig_len, s32 dsa) {
    void *ctx = func_00517808();
    s32 (*callback)(s32, s32, s32, s32, s32, s32) = *(s32 (**)(s32, s32, s32, s32, s32, s32))((u8 *)ctx + 0x34);
    s32 ret;
    if (callback == 0) {
        ERR_put_error(0xA, 0x6C, 0xE, 0, 0);
        ret = -1;
    } else {
        ret = callback(type, digest, digest_len, signature, sig_len, dsa);
    }
    return ret;
}
