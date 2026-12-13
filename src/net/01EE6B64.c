/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

extern u8 D_0019B4F8[];
extern s32 func_01EE6B80(s32, char *, void *, s32, s32, u8 *);

s32 func_01EE6B64(s32 destination, char *path, void *fields, s32 option, s32 flag)
{
    return func_01EE6B80(destination, path, fields, option, flag, D_0019B4F8);
}
