#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern void func_L00_00599928(s32, s32);
extern u8 view_cameras_short[];

// Writes nine fields into the 0x470-byte records of `view_cameras_short`, each record picked by the object's method at +0x4C.
void vehicle_turret_camera_setup_l41(u8 *arg0) {
    u8 *temp_s0;
    u8 *rec;
    s32 k;

    temp_s0 = *(u8 **)(*(u8 **)(*(u8 **)(arg0 + 0xAC) + 0x268) + 0x2B8);
    if (temp_s0 != NULL && temp_s0[0x266D] != 0) {
        func_L00_00599928(0x12, *(s32 *)(temp_s0 + 0x2F00));
        k = ((s32 (*)(u8 *))*(s32 *)(*(u8 **)(temp_s0 + 0x14) + 0x4C))(temp_s0);
        rec = view_cameras_short + k * 0x470;
        *(f32 *)(rec + 0x20) = 0.3f;
        k = ((s32 (*)(u8 *))*(s32 *)(*(u8 **)(temp_s0 + 0x14) + 0x4C))(temp_s0);
        rec = view_cameras_short + k * 0x470;
        *(s32 *)(rec + 0x28) = 0x18;
        k = ((s32 (*)(u8 *))*(s32 *)(*(u8 **)(temp_s0 + 0x14) + 0x4C))(temp_s0);
        rec = view_cameras_short + k * 0x470;
        *(s32 *)(rec + 0x2C) = 0;
        k = ((s32 (*)(u8 *))*(s32 *)(*(u8 **)(temp_s0 + 0x14) + 0x4C))(temp_s0);
        rec = view_cameras_short + k * 0x470;
        *(f32 *)(rec + 0x30) = 0.1f;
        k = ((s32 (*)(u8 *))*(s32 *)(*(u8 **)(temp_s0 + 0x14) + 0x4C))(temp_s0);
        rec = view_cameras_short + k * 0x470;
        *(s32 *)(rec + 0x38) = 0x18;
        k = ((s32 (*)(u8 *))*(s32 *)(*(u8 **)(temp_s0 + 0x14) + 0x4C))(temp_s0);
        rec = view_cameras_short + k * 0x470;
        *(s32 *)(rec + 0x2C) = 0;
        k = ((s32 (*)(u8 *))*(s32 *)(*(u8 **)(temp_s0 + 0x14) + 0x4C))(temp_s0);
        rec = view_cameras_short + k * 0x470;
        *(f32 *)(rec + 0x40) = 0.01f;
        k = ((s32 (*)(u8 *))*(s32 *)(*(u8 **)(temp_s0 + 0x14) + 0x4C))(temp_s0);
        rec = view_cameras_short + k * 0x470;
        *(s32 *)(rec + 0x48) = 0x18;
        k = ((s32 (*)(u8 *))*(s32 *)(*(u8 **)(temp_s0 + 0x14) + 0x4C))(temp_s0);
        rec = view_cameras_short + k * 0x470;
        *(s32 *)(rec + 0x2C) = 0;
    }
}
