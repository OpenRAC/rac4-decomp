#include "common.h"

extern void func_00481900(s32, s32, void *, s32, s32, s32, f32);
extern void func_004889E0(s32, s32, f32);
extern void func_L01_003D7540(void);

// When event is 0, calls func_004889E0(moby, 25, 0.0); when it is 4, calls func_00481900 with 3 and
// func_L01_003D7540, then func_004889E0(moby, 0, 1.0). Returns 1.
s32 func_L01_003D74B8(s32 moby, s32 event) {
    switch (event) {
    case 0:
        func_004889E0(moby, 0x19, 0.0f);
        break;
    case 4:
        func_00481900(moby, 3, (void *)func_L01_003D7540, 0, 0, 0, 0.0f);
        func_004889E0(moby, 0, 1.0f);
        break;
    }
    return 1;
}
