/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BB838. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 libc_strlen(const char *);
extern s32 buffer_gets(void *, const char *, s32);

s32 func_L00_00516C20(void *arg0, const char *arg1) {
    return buffer_gets(arg0, arg1, libc_strlen(arg1));
}
