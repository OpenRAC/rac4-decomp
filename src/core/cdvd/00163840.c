#include "common.h"
#include "names/core.h"

extern void func_001634F0(f32 fparg0);
extern s32 disc_read_is_busy(void);
extern s32 D_21D940[];

/* Records a disc read request from the seven arguments, marks it queued and runs the read state
   machine. Always returns 1. */
s32 func_00163840(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 *request;

    disc_read_is_busy();
    request = D_21D940;
    request[4] = arg6;
    request[5] = arg0;
    request[8] = arg1;
    request[9] = arg2;
    request[10] = arg3;
    request[11] = arg4;
    request[3] = arg5;
    request[2] |= 1;
    func_001634F0(0.0f);
    return 1;
}
