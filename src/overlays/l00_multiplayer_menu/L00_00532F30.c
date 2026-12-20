/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* PAL donor: src/pal/game/003FF980.c (85133d8c). */
extern s32 func_003FE928(s32, s32 *, s32, s32);
extern s32 func_00408528(s32, s32, s32);
extern void func_003FE6F0(s32, const char *, s32);
extern char D_L00_004A2FB8[];

/* Checks and stores an eight-byte record. */
void func_L00_00532F30(s32 arg0, s32 arg1) {
    s32 slot;
    if (func_003FE928(arg0, &slot, arg1, 8) == 0 && func_00408528(arg0, slot, 8) == 0) {
        func_003FE6F0(arg0, D_L00_004A2FB8, slot);
    }
}
