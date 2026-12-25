/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"

extern void func_L00_00719880(void *arg0, s32 arg1, s32 arg2);
extern void func_L00_0071AB38(void *);
extern void func_L00_0071AB68(void *, s32);
extern void func_L00_0071ABD8(void *, s32);
extern void func_L00_0071ACC0(void *, s32);
extern s32 func_L00_0071AB60(void *);

s32 func_L00_00719B80(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8) STACK_ARGS;

/* Sets up the object at 0x100 with a count clamped to 199, then sends event 0x27 with its byte at
   0x278 swapped, and starts it. Returns 0 if there is no object. */
s32 func_L00_00719B80(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8) {
    u8 *o = *(u8 **)((u8 *)arg0 + 0x100);
    s32 n;
    u8 old;

    if (o != 0) {
        func_L00_0071AB38(o);
        func_L00_0071AB68(o, arg2);
        func_L00_0071ABD8(o, arg5);
        n = arg4 - 1;
        *(s32 *)(o + 0x358) = n < 200 ? n : 199;
        func_L00_0071ACC0(o, arg6);
        old = *(o + 0x278);
        *(o + 0x278) = arg8;
        func_L00_00719880(arg0, 0x27, arg7);
        *(o + 0x278) = old;
        return func_L00_0071AB60(o);
    }
    return 0;
}
