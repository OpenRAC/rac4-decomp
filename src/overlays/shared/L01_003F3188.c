#include "common.h"

typedef int u128 __attribute__((mode(TI)));
extern void func_L01_00446848(u128, u128, s32, s32, f32, f32, f32, f32, f32, f32);

// Draws with the colour chosen by the extension's state byte and override colour.
void func_L01_003F3188(u8 *arg0, u128 arg1, u128 arg2) {
    u8 *ext;

    ext = *(u8 **)(arg0 + 0xAC);
    if (ext[0x3B] == 0) {
        func_L01_00446848(arg1, arg2, 0xC, 0x7F3070FF, 2.0f, 1.0f, 0.7f, 1.01f, 1.1f, 0.991f);
    } else if (*(s32 *)(ext + 0x9C) == 0) {
        func_L01_00446848(arg1, arg2, 0xC, 0x7FFF8000, 2.0f, 1.0f, 0.7f, 1.01f, 1.1f, 0.991f);
    } else {
        func_L01_00446848(arg1, arg2, 0xC, *(s32 *)(ext + 0x9C), 2.0f, 1.0f, 0.7f, 1.01f, 1.1f, 0.991f);
    }
}
