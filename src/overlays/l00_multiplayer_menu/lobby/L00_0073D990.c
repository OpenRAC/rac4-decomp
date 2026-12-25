#include "common.h"
#include "names/core.h"

/* passes a buffer and the global values to `libc_sprintf`, then hands a 3-word block to func_L00_00709AC8 */
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void func_L00_00709AC8(void *arg0);
extern s8 D_00221170[];
extern s32 D_00223404;

/* Builds a request holding the current request type, a target value and a text formatted from
   two arguments, and sends it. */
void func_L00_0073D990(s32 target, s32 arg1, s32 arg2) {
    struct {
        s32 sp[3];
        s8 pad[15];
        s8 buf[0x185];
    } request;

    request.sp[0] = D_00223404;
    request.sp[1] = 1;
    libc_sprintf(request.buf, D_00221170, arg1, arg2);
    request.sp[2] = target;
    func_L00_00709AC8(request.sp);
}
