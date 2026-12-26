/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void func_004FAD28(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);

// Refresh the cached resource for the owner's current id; returns 0 if it cannot be acquired.
s32 evp_md_ctx_set_data_size(s32 *arg0) {
    s32 *owner;
    arg0[1] = 0;
    owner = (s32 *)arg0[0];
    if (owner != 0 && arg0[2] != owner[14]) {
        if (arg0[3] != 0) {
            libc_memset((void *)arg0[3], 0, arg0[2]);
            func_004FAD28(arg0[3]);
            owner = (s32 *)arg0[0];
        }
        arg0[3] = (s32)crypto_malloc(owner[14]);
        if (arg0[3] == 0) {
            ERR_put_error(6, 0x74, 0x21, 0, 0);
            return 0;
        }
        arg0[2] = ((s32 *)arg0[0])[14];
    }
    if (arg0[3] != 0) {
        libc_memset((void *)arg0[3], 0, arg0[2]);
    }
    return 1;
}
