/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/004795A8.c, with the US names. */
#include "common.h"

extern s32 D_00171D38[];
extern f32 D_0021DDE8;
extern f32 D_0021DDEC;
extern f32 D_0021DDF0;
extern f32 D_0021DDF4;
extern f32 D_0021DDF8;
extern f32 D_0021DDFC;
extern s32 D_0021DE00;
extern f32 D_0021DE04;

void func_00478C80(s32 level) {
    D_00171D38[0] = level;
    if (level == 0) {
        D_0021DDE8 = 1.0f;
        D_0021DDEC = 1.0f;
        D_0021DDF0 = 1.0f;
        D_0021DDF4 = 0.0166666675f;
        D_0021DDF8 = 0.000277777785f;
        D_0021DDFC = 4.62962953e-06f;
        D_0021DE00 = 5;
        D_0021DE04 = 0.0166666675f;
    } else if (level == 1) {
        D_0021DDE8 = 1.20000005f;
        D_0021DDEC = 1.44000006f;
        D_0021DDF0 = 0.833333313f;
        D_0021DDF4 = 0.0200000014f;
        D_0021DDF8 = 0.000400000019f;
        D_0021DDFC = 7.99999998e-06f;
        D_0021DE00 = 6;
        D_0021DE04 = 0.0199999996f;
    } else if (level == 2) {
        D_0021DDE8 = 2.0f;
        D_0021DDEC = 2.0f;
        D_0021DDF0 = 2.0f;
        D_0021DDF4 = 0.0333333351f;
        D_0021DDF8 = 0.00111111114f;
        D_0021DDFC = 3.70370362e-05f;
        D_0021DE00 = 10;
        D_0021DE04 = 0.0333333351f;
    } else if (level == 3) {
        D_0021DDE8 = 4.0f;
        D_0021DDEC = 4.0f;
        D_0021DDF0 = 4.0f;
        D_0021DDF4 = 0.0666666701f;
        D_0021DDF8 = 0.00444444455f;
        D_0021DDFC = 0.00029629629f;
        D_0021DE00 = 20;
        D_0021DE04 = 0.0666666701f;
    }
}
