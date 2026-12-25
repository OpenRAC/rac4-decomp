/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

extern void *func_00517808(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
/* Calls the installed DSA sign setup function, or returns -1 with an error if there is none. */
s32 dsa_method_sign_setup(s32 dsa, s32 bn_ctx, s32 kinv_out, s32 r_out) {
    void *ctx = func_00517808();
    s32 (*callback)(s32, s32, s32, s32) = *(s32 (**)(s32, s32, s32, s32))((u8 *)ctx + 0x2C);
    if (callback == 0) {
        ERR_put_error(0xA, 0x6A, 0xE, 0, 0);
        return -1;
    }
    return callback(dsa, bn_ctx, kinv_out, r_out);
}
