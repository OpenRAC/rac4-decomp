/* Ported from func_L39_004E36B0 in OpenRAC rac3-uya-decomp-pal (src/levels/39_multiplayer_menu/L39_004E36B0.c, GPL-3): the rac3 contributors' C, renamed to rac4's symbols. */
/* cflags: -O2 -G0 */
#include "common.h"
extern s32 func_L00_0051F548(void *, s32, u8 *, u32 *, u32, s32, s32, s32);
extern s32 func_L00_0051F968(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 func_L00_0051FAB8(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 func_L00_0051FCB8(void *, s32, s32, u32 *, u32, s32, u32, s32);
extern s32 func_L00_0051FDC0(void *, s32, s32, u32 *, u32, s32, u32, s32);

s32 func_L00_0051F4B0(void *arg0, s32 arg1, s32 arg2, u32 *arg3, u32 arg4, s32 arg5, u32 arg6, s32 arg7) {
    switch (arg1) {
    case 1:
    case 10:
        return func_L00_0051F548(arg0, arg1, (u8 *)arg2, arg3, arg4, arg5, arg6, arg7);
    case 4:
        return func_L00_0051FDC0(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    case 2:
        return func_L00_0051F968(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    case 3:
        return func_L00_0051FAB8(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    case 9:
        return func_L00_0051FCB8(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    return 2;
}
