#include "common.h"

extern s32 func_L00_00516C48(void *object, s32 command, s32 option, s32 valueAddress);

/* Pass the final argument by address and return the handler result. */
s32 func_L00_00516C28(void *object, s32 command, s32 option, s32 value)
{
    s32 argument = value;
    return func_L00_00516C48(object, command, option, (s32)&argument);
}
