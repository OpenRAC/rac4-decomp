#include "common.h"
#include "names/levels.h"

extern s32 bio_ctrl(void *object, s32 command, s32 option, s32 valueAddress);

/* Pass the final argument by address and return the handler result. */
s32 func_L00_00516C28(void *object, s32 command, s32 option, s32 value)
{
    s32 argument = value;
    return bio_ctrl(object, command, option, (s32)&argument);
}
