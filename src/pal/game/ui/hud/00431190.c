#include "ui_object.h"

extern s32 D_0021DE3C;

s32 func_00506BB8(void);
s32 func_00507C40(s32 arg0);
s32 func_005064A8(s32 arg0, f32 arg1);

/* In the given menu context, sets the value on 20 consecutive elements (0x1D0001 onwards) when
   it lies between 0 and 1, then restores the previous context. */
void func_00431190(s32 context, f32 value)
{
    s32 previous_context;
    s32 i;

    previous_context = func_00506BB8();
    func_00506B70(context);
    if (func_00507C40(0x1D0000) == 0) {
        func_00506B70(previous_context);
        return;
    }
    if (D_0021DE3C == 0) {
        for (i = 0; i < 0x14; i++) {
            if (value <= 0.0f) {
                continue;
            }
            if (value < 1.0f) {
                func_005064A8(0x1D0001 + i, value);
            }
        }
    }
    func_00506B70(previous_context);
}
