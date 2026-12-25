/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
extern u8 *func_00490968(s32);
extern void func_00491920();

u8 *func_00491AC0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) STACK_ARGS;

/* Allocates a record of kind 2 and hands it with all nine arguments to func_00491920; returns it, or 0. */
u8 *func_00491AC0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8)
{
    u8 *p;

    p = func_00490968(2);
    if (p != 0) {
        func_00491920(p, arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    return p;
}
