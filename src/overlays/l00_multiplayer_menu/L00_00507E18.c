/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004CC018 (src/levels/39_multiplayer_menu/L39_004CBF70.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

extern s32 func_L00_0051CE60(void *);

s32 func_L00_00507E18(void *arg0) {
    if (func_L00_00500D30(2) != 0) {
        return func_L00_0051CE60(arg0);
    }
    return 0;
}
