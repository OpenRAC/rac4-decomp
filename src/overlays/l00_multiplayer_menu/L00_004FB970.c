/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BFB70 (src/levels/39_multiplayer_menu/L39_004BF3A0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

 

extern u32 func_L00_004FE268(void);
extern u32 func_L00_004FE270(u32);
extern u32 func_L00_004FDA18(u32);

s32 func_L00_004FB970(u32 n) {
    u32 m = func_L00_004FE268();
    if (n < m) {
        return func_L00_004FE270(n);
    }
    return func_L00_004FDA18(n - m);
}
