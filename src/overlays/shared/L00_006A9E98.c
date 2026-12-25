/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 func_L00_006AA3D0();
s32 func_L00_006AAE40();
s32 func_L00_006EBFE8();
s32 vehicles_update();
s32 func_L00_006F6E68();
s32 func_L00_006F9558();
extern s32 D_0021E6B4_[];
#define D_0021E6B4 (D_0021E6B4_[0])

/* Runs the per-frame updates in turn, including the two sets of object lists, and one more
   update when `is_multiplayer` is 1. */
void func_L00_006A9E98(void) {
    func_L00_006EBFE8();
    vehicles_update();
    func_L00_006F6E68();
    func_L00_006AAE40();
    func_L00_006AA3D0();
    if (is_multiplayer == 1) {
        func_L00_006F9558();
    }
}
