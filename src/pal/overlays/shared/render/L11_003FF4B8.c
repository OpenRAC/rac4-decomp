/* cflags:  */
#include "common.h"
#include "names/pal/level_11.h"
#include "names/pal/levels.h"

s32 meteor_draw(s32 arg0);
s32 meteor_list_head = 0;

/* Draws every meteor on the list headed by `meteor_list_head`, following the link at pvars+0x64. */
s32 func_L11_003FF4B8(void)
{
    s32 i;
    s32 result;

    for (i = meteor_list_head; i; i = *(u32 *)(result + 100)) {
        meteor_draw(i);
        result = *(s32 *)(i + 172);
    }
    return result;
}