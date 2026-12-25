#include "common.h"
#include "names/pal/core.h"

extern s32 D_00222164;
extern s32 D_00222168;
extern s32 D_0022216C;
extern s32 D_00222170;
extern char D_00355220[0x80];
extern char D_003552A0[0x80];
extern char *libc_strcpy(char *dst, const char *src);

/* Copy the text to the first of two buffers whose timer has run out, with its owner and duration. */
void func_00549050(const char *text, s32 slot, s32 duration)
{
    s32 *timer;
    s32 *owner;
    char *dst;

    if (!text || duration <= 0 || slot < 0) {
        return;
    }
    timer = &D_00222164;
    owner = &D_0022216C;
    dst = D_00355220;
    if (D_00222164 > 0 && D_00222168 > 0) {
        return;
    }
    if (*timer > 0) {
        timer = &D_00222168;
        owner = &D_00222170;
        dst = D_003552A0;
    }
    *timer = (duration * 5 + 2) / 6;
    *owner = slot;
    libc_strcpy(dst, text);
}
