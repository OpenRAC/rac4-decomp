#include "common.h"

extern s32 func_L00_007647B0(s32 identifier);

// Resets the part's counter and sets its slot from the list position and bounds.
void func_L00_00760110(u8 *a0) {
    s32 var;
    s32 pos;
    s32 base;

    *(s32 *)(a0 + 0x264) = 0;
    func_L00_007647B0(0xAF);
    pos = *(s32 *)(a0 + 0x274);
    if (pos < *(s32 *)(a0 + 0x268)) {
        base = *(s32 *)(a0 + 0x260) - 0xC;
        var = pos - base;
    } else {
        var = 0xC;
    }
    *(s32 *)(a0 + 0x230) = var;
}
