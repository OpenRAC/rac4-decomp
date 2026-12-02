/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

extern s32 func_01EA7EC8(void *arg0, void *arg1);
extern s32 func_01EAB270();
extern void func_01EC87E8(void *arg0);

/* Runs the entry cleanup for an object and moves its state on to 0xC when it was 2. */
s32 func_01EC49F0(u8 *arg0)
{
    s32 flag;
    s32 ret;
    u32 i;
    s32 e;
    s32 *p;

    flag = 0;
    ret = func_01EA7EC8(*(void **)(*(u8 **)(arg0 + 0x9C) + 0x1C), &flag);
    if (ret != 0) {
        return ret;
    }
    if (flag != 0) {
        i = 0;
        p = (s32 *)(arg0 + 0x94);
        do {
            e = *p++;
            if (e != 0) {
                func_01EAB270(e + 0x20);
                func_01EAB270(e + 0x28);
                func_01EAB270(e + 0x34);
            }
            i++;
        } while (i < 2);
        if (*(s32 *)(arg0 + 8) == 2) {
            func_01EC87E8(arg0);
            *(s32 *)(arg0 + 8) = 0xC;
        }
    }
    return 0;
}
