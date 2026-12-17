/* cflags: -O2 -G8 */
#include "common.h"

#include "ui_object.h"

extern s32 func_00504F68(u32, s32);
extern s32 func_00506508(u32, s32, s32);
extern s32 func_00430E80(u32);
extern s32 func_005058E0(u32, f32, f32);
extern s32 func_00504B90(u32, f32);
extern s32 func_00505DD0(u32, s32);
extern u32 func_00498918(s32, s32);
extern s32 func_00505328(s32, u32);
extern s32 func_00505040(u32, s32);
extern s32 func_004A09E8(u32);

s32 func_004A0220(s32 parent, s32 slot)
{
    s32 i, j;

    func_00506B70(((u32)slot << 6) + 0x140002);
    func_00504F68(((u32)slot << 6) + 0x140002, 0);
    func_00506B70(((u32)slot << 6) + 0x140006);
    func_00506508(((u32)slot << 6) + 0x140006, 8, 1);
    func_00506B70(((u32)slot << 6) + 0x140007);
    func_00506508(((u32)slot << 6) + 0x140007, 2, 1);
    func_00430E80(((u32)slot << 6) + 0x140008);
    func_005058E0(((u32)slot << 6) + 0x140008, 0.015f, 0.015f * 5.0f);
    func_00504B90(((u32)slot << 6) + 0x140008, -0.785398f);
    func_00505DD0(((u32)slot << 6) + 0x140007, ((u32)slot << 6) + 0x140008);
    func_00430E80(((u32)slot << 6) + 0x140009);
    func_005058E0(((u32)slot << 6) + 0x140009, 0.015f, 0.015f * 5.0f);
    func_00504B90(((u32)slot << 6) + 0x140009, 0.785398f);
    func_00505DD0(((u32)slot << 6) + 0x140007, ((u32)slot << 6) + 0x140009);
    func_00430E80(((u32)slot << 6) + 0x14000A);
    func_005058E0(((u32)slot << 6) + 0x14000A, 0.015f, 0.015f * 5.0f);
    func_00504B90(((u32)slot << 6) + 0x14000A, 0.785398f);
    func_00505DD0(((u32)slot << 6) + 0x140007, ((u32)slot << 6) + 0x14000A);
    func_00430E80(((u32)slot << 6) + 0x14000B);
    func_005058E0(((u32)slot << 6) + 0x14000B, 0.015f, 0.015f * 5.0f);
    func_00504B90(((u32)slot << 6) + 0x14000B, -0.785398f);
    func_00505DD0(((u32)slot << 6) + 0x140007, ((u32)slot << 6) + 0x14000B);
    func_00505DD0(((u32)slot << 6) + 0x140006, ((u32)slot << 6) + 0x140007);
    func_00430E80(((u32)slot << 6) + 0x140004);
    func_00505DD0(((u32)slot << 6) + 0x140006, ((u32)slot << 6) + 0x140004);
    func_00430E80(((u32)slot << 6) + 0x140005);
    func_00505328(((u32)slot << 6) + 0x140005, func_00498918(1, 0));
    func_00505DD0(((u32)slot << 6) + 0x140006, ((u32)slot << 6) + 0x140005);
    func_00505DD0(((u32)slot << 6) + 0x140002, ((u32)slot << 6) + 0x140006);

    for (i = 0; i < 8; i++) {
        func_00430E80(((u32)slot << 6) + 0x14000D + i * 2);
        func_00505040(((u32)slot << 6) + 0x14000D + i * 2, 1);
        func_00505328(((u32)slot << 6) + 0x14000D + i * 2, 0x40202020);
        func_00505DD0(((u32)slot << 6) + 0x140002, ((u32)slot << 6) + 0x14000D + i * 2);
    }
    func_00430E80(((u32)slot << 6) + 0x140003);
    func_00504F68(((u32)slot << 6) + 0x140003, 0);
    func_00505DD0(((u32)slot << 6) + 0x140002, ((u32)slot << 6) + 0x140003);
    for (j = 0; j < 8; j++) {
        func_004A09E8(((u32)slot << 6) + 0x14000E + j * 2);
        func_00505040(((u32)slot << 6) + 0x14000E + j * 2, 1);
        func_00504E68(((u32)slot << 6) + 0x14000E + j * 2, 3, 3);
        func_00505DD0(((u32)slot << 6) + 0x140002, ((u32)slot << 6) + 0x14000E + j * 2);
    }
    func_004A09E8(((u32)slot << 6) + 0x14000C);
    func_00505040(((u32)slot << 6) + 0x14000C, 1);
    func_00504E68(((u32)slot << 6) + 0x14000C, 3, 3);
    func_00505328(((u32)slot << 6) + 0x14000C, 0x80D0D0D0);
    func_00505DD0(((u32)slot << 6) + 0x140002, ((u32)slot << 6) + 0x14000C);
    return func_00505DD0(parent, ((u32)slot << 6) + 0x140002);
}
