/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004B9570 (src/levels/39_multiplayer_menu/L39_004B9160.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern s32 D_00498D74;
extern s32 D_00498D7C;
extern s32 func_00498D80;
extern s32 func_00126BF0(s32);
extern void func_L00_00566270(void *);
extern s32 func_L00_00566290(void);

s32 func_L00_004F5370(void) {
    s32 ret;

    if (func_00126BF0(func_00498D80) < 0) {
        ret = ((s32 (*)(s32))func_L00_00566270)(D_00498D74);
    } else {
        ret = ((s32 (*)(s32))func_L00_00566290)(D_00498D7C);
    }
    return ret;
}
