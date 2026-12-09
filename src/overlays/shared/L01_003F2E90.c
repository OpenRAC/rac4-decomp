#include "common.h"

extern f32 func_L00_005E6118(f32, f32);
void func_L01_003F1D48(void *arg0, f32 arg1);

// Calls func_L01_003F1D48 with a computed value when the extension's float field is above 2.0.
void func_L01_003F2E90(void *arg0) {
    void *ext;

    ext = *(void **)((u8 *)arg0 + 0xAC);
    if (*(f32 *)((u8 *)ext + 0x2C) > 2.0f) {
        func_L01_003F1D48(arg0, func_L00_005E6118(0.3f, 0.5f));
    }
}
