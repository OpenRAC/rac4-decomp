#include "common.h"

extern s32 D_00171DB8[];
extern f32 D_0021DE70;
extern f32 D_0021DE74;
extern f32 D_0021DE78;
extern f32 D_0021DE7C;
extern f32 D_0021DE80;
extern f32 D_0021DE84;
extern s32 D_0021DE88;
extern f32 D_0021DE8C;

void func_004795A8(s32 level) {
    D_00171DB8[0] = level;
    if (level == 0) {
        D_0021DE70 = 1.0f;
        D_0021DE74 = 1.0f;
        D_0021DE78 = 1.0f;
        D_0021DE7C = 0.0166666675f;
        D_0021DE80 = 0.000277777785f;
        D_0021DE84 = 4.62962953e-06f;
        D_0021DE88 = 5;
        D_0021DE8C = 0.0166666675f;
    } else if (level == 1) {
        D_0021DE70 = 1.20000005f;
        D_0021DE74 = 1.44000006f;
        D_0021DE78 = 0.833333313f;
        D_0021DE7C = 0.0200000014f;
        D_0021DE80 = 0.000400000019f;
        D_0021DE84 = 7.99999998e-06f;
        D_0021DE88 = 6;
        D_0021DE8C = 0.0199999996f;
    } else if (level == 2) {
        D_0021DE70 = 2.0f;
        D_0021DE74 = 2.0f;
        D_0021DE78 = 2.0f;
        D_0021DE7C = 0.0333333351f;
        D_0021DE80 = 0.00111111114f;
        D_0021DE84 = 3.70370362e-05f;
        D_0021DE88 = 10;
        D_0021DE8C = 0.0333333351f;
    } else if (level == 3) {
        D_0021DE70 = 4.0f;
        D_0021DE74 = 4.0f;
        D_0021DE78 = 4.0f;
        D_0021DE7C = 0.0666666701f;
        D_0021DE80 = 0.00444444455f;
        D_0021DE84 = 0.00029629629f;
        D_0021DE88 = 20;
        D_0021DE8C = 0.0666666701f;
    }
}
