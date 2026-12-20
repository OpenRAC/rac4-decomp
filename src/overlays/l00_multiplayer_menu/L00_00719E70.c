/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/L00_0071DCD8.c, with the US names. */
#include "common.h"

typedef struct Type2 {
    u8 pad0[632];
    u8 f274;
} Type2;

typedef struct Type1 {
    u8 pad0[252];
    Type2 *f0F8;
} Type1;

extern void func_L00_00719880(void *arg0, s32 arg1, s32 arg2);
extern void func_L00_00763480(void *arg0);
extern void func_L00_007634B0(void *arg0, s32 arg1);

/* runs the first child's step, then the second child's step when its byte at 0x274 is zero */
void func_L00_00719E70(Type1 *arg0, s32 arg1, s32 arg2) {
    Type2 *temp_s0;

    temp_s0 = arg0->f0F8;
    if (temp_s0 != NULL) {
        func_L00_00763480(temp_s0);
        func_L00_00719880(arg0, 38, arg2);
        if (temp_s0->f274 == 0) {
            func_L00_007634B0(temp_s0, arg1);
        }
    }
}
