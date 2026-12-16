#include "ui_object.h"


extern s32 D_307B30[];
extern u8 *D_003367B8[];
/* Keep the retail gp-relative load. The strong definition is in game/004A3848.c. */
s32 D_0021F678 __attribute__((weak)) = 0;
extern s32 D_0021EDD4, D_0021EDD8;
extern u8 D_00171DEB[];
extern const f32 D_003D14F0[5][2];
extern const f32 D_003D1518[4][3][2];
extern const f32 D_003D1578[4][3][2];

extern s32 func_004A0870(u32);
extern s32 func_004A09E8(u32);
extern s32 func_00430E80(u32);
extern s32 func_00504238(s32, f32, f32);
extern s32 func_00504F68(s32, s32);
extern s32 func_00505040(u32, s32);
extern s32 func_00505328(s32, u32);
extern s32 func_00505410(u32, f32);
extern s32 func_005058E0(s32, f32, f32);
extern s32 func_00505B70(s32, s32);
extern s32 func_00505DD0(s32, u32);
extern s32 func_005065F8(u32, s32, s32);
extern s32 func_005066C0(u32, s32, s32);

/* Construct the message display and select the slot layout for the active players. */
void func_004A2EA8(void)
{
    s32 remaining;
    u8 **slot;
    f32 y, half;

    D_307B30[2] = 0;
    D_307B30[7] = 0;
    D_307B30[9] = 0;
    for (remaining = 10 - 1, slot = D_003367B8; remaining >= 0; --remaining, ++slot) {
        u8 *player = *slot;
        if (player != NULL && player[0x266D] != 0) {
            ++D_0021F678;
        }
    }

    func_00506B70(0xE0000);
    func_004A0870(0xE0002);
    func_00505040(0xE0002, 1);
    func_00505328(0xE0002, 0x80D0D0D0U);
    func_00505410(0xE0002, 0.0f);
    func_005065F8(0xE0002, 1, 1);
    func_005066C0(0xE0002, 0x1000, 1);
    y = 0.9f;
    if (D_0021EDD4 == 0 && D_0021EDD8 == 1) {
        y = 0.3999999761581421f;
    }
    half = 0.5f;
    func_00504238(0xE0002, half, y);
    func_005058E0(0xE0002, 0.40625f, 1.0f);
    func_00505DD0(0xE0000, 0xE0002);

    func_004A09E8(0xE0001);
    func_00504238(0xE0001, half, 0.47f);
    func_00504D68(0xE0001, 0x40, 1);
    func_00504F68(0xE0001, 0);
    func_00505DD0(0xE0000, 0xE0001);

    if (D_0021F678 < 2) goto single;
    if (D_0021F678 != 2) goto general;
    if (D_00171DEB[0] == 0) goto general;

    {
        s32 row;
        for (row = 0; row < 4; ++row) {
            const f32 (*position)[2] = D_003D1578[row];
            s32 rowBase = row + 0xE0003;
            s32 handle = (row << 1) + rowBase;
            s32 j;
            for (j = 2; j >= 0; --j, ++handle, ++position) {
                func_00430E80(handle);
                func_00504238(handle, (*position)[0], (*position)[1]);
                func_00505328(handle, 0x80D0D0D0U);
                func_00504F68(handle, 0);
                func_005058E0(handle, 0.034375f, 0.05f);
                func_00505DD0(0xE0000, handle);
            }
        }
    }
    goto done;

general:
    {
        s32 row;
        for (row = 0; row < 4; ++row) {
            const f32 (*position)[2] = D_003D1518[row];
            s32 rowBase = row + 0xE0003;
            s32 handle = (row << 1) + rowBase;
            s32 j;
            for (j = 2; j >= 0; --j, ++handle, ++position) {
                func_00430E80(handle);
                func_00504238(handle, (*position)[0], (*position)[1]);
                func_00505328(handle, 0x80D0D0D0U);
                func_00504F68(handle, 0);
                func_005058E0(handle, 0.05f, 0.05f);
                func_00505DD0(0xE0000, handle);
            }
        }
    }
    goto done;

single:
    {
        s32 i = 0;
        s32 handleBase = 0xE0003;
        const f32 (*position)[2] = D_003D14F0;
        for (; i < 5; ++i, ++position) {
            s32 handle = i + handleBase;
            func_00430E80(handle);
            func_00504238(handle, (*position)[0], (*position)[1]);
            func_00505328(handle, 0x80D0D0D0U);
            func_00504F68(handle, 0);
            func_005058E0(handle, 0.05f, 0.05f);
            func_00505DD0(0xE0000, handle);
        }
    }
done:
    func_00505B70(0x16, 0xE0000);
}
