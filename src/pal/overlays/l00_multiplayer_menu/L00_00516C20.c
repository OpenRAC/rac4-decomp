/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BB838. */
#include "common.h"

extern s32 func_0011AB04(const char *);
extern s32 func_L00_00516AB0(void *, const char *, s32);

s32 func_L00_00516C20(void *arg0, const char *arg1) {
    return func_L00_00516AB0(arg0, arg1, func_0011AB04(arg1));
}
