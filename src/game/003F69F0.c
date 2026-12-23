/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003FF440(s32, s32 *, s32 *, s32, s32, s32);
extern void func_003FD538(s32 *);

/* Finalize and release the encryption context. Return the finalization
 * status. */
s32 func_003F69F0(s32 context) {
    s32 tail[4];
    s32 length;
    s32 status;

    /* do-while(0), as in the other steps of this file's group: without it the compiler gives 72
     * bytes, not retail's 76. */
    do {
        status = func_003FF440(context, tail, &length, 0, 0, 0);
    } while (0);
    func_003FD538(&context);
    return status;
}
