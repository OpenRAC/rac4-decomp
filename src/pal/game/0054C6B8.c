/* cflags: @divpad */
#include "common.h"

typedef struct {
    s32 state;
    s32 timer;
    s32 pad8[3];
    f32 fade;
} Fade;

extern s32 func_00453CE8(s32 *);
extern void func_004F6150(f32);

extern Fade D_00355DA0;
extern s32 D_00355330[];

s32 func_0054C6B8(s32 arg0) {
    s32 ret = 0;

    switch (D_00355DA0.state) {
    case 0:
        if (func_00453CE8(&D_00355DA0.timer)) {
            D_00355DA0.state = 1;
            D_00355DA0.timer = 75;
        } else {
            D_00355DA0.fade = (f32)D_00355DA0.timer / 75.0f;
        }
        break;
    case 1:
        if (func_00453CE8(&D_00355DA0.timer)) {
            D_00355DA0.state = 2;
            D_00355DA0.timer = 25;
        }
        D_00355DA0.fade = 0.0f;
        break;
    case 2:
        ret = 0;
        if (func_00453CE8(&D_00355DA0.timer)) {
            ret = arg0;
        }
        D_00355DA0.fade = 1.0f - (f32)D_00355330[0] / 25.0f;
        break;
    }
    func_004F6150(0.0f);
    return ret;
}
