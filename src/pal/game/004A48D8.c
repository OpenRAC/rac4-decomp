/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    s32 flags;
    u8 pad4[0xC];
    char label[96];
    char text[32];
    char left[32];
    char right[32];
    f32 x;
    f32 y;
    f32 timer;
    s32 active;
    u8 padE0[0xC];
} State;

typedef struct {
    f32 x, y;
} Position;

extern State D_00307C58[];
extern u8 D_00171DB8[];
extern s32 D_0021EE54, D_0021EE58;
extern Position D_003D16F0[], D_003D1718[], D_003D1648[], D_003D16C8[];
extern f32 D_003D16B0[], D_003D1670[], D_003D1548[], D_003D1530[];
extern s32 func_00505B20(void);
extern s32 func_004977E0(s32);
extern u32 func_004989C0(s32, s32);
extern s32 func_00506B70(u32);
extern s32 func_004A09E8(u32);
extern s32 func_00504238(s32, f32, f32);
extern s32 func_005058E0(u32, f32, f32);
extern s32 func_00505040(u32, s32);
extern s32 func_00504E68(s32, s32, s32);
extern s32 func_00504F68(u32, s32);
extern s32 func_00505DD0(u32, s32);
extern s32 func_005062D0(s32, const char *);
extern s32 func_00430E80(u32);
extern s32 func_005056C8(s32, s32, s32, s32, s32);
extern s32 func_00505410(u32, f32);
extern s32 func_004A06F8(u32);
extern s32 func_00505328(s32, u32);
extern s32 func_005048B8(s32, f32, f32);
extern s32 func_004A0870(u32);
extern s32 func_00504AA8(u32, f32);
extern s32 func_005065F8(u32, s32, s32);
extern s32 func_005066C0(u32, s32, s32);
extern s32 func_00505B70(s32, s32);

/* Set up the player's text labels, panels and timer in UI group 0xE. */
void func_004A48D8(void)
{
    s32 player = func_00505B20();
    s32 layout = func_004977E0(player);
    State *state = &D_00307C58[player];
    u32 a, b, c;
    f32 x, y, base;

    a = ((u32)(s32)((func_004989C0(player, 3) >> 24) * 0.5f) << 24) | (func_004989C0(player, 3) & 0xFFFFFF);
    b = ((u32)(s32)((func_004989C0(player, 0) >> 24) * 0.5f) << 24) | (func_004989C0(player, 0) & 0xFFFFFF);
    c = ((u32)(s32)((func_004989C0(player, 2) >> 24) * 0.5f) << 24) | (func_004989C0(player, 2) & 0xFFFFFF);
    state->x = 0.0f;
    state->y = 0.0f;
    state->timer = 0.0f;
    state->active = 0;
    func_00506B70(0xE0000);

    func_004A09E8(0xE0007);
    func_00504238(0xE0007, D_003D16F0[layout].x, D_003D16F0[layout].y);
    func_005058E0(0xE0007, 0.8f, 0.8f);
    func_00505040(0xE0007, 1);
    func_00504E68(0xE0007, 3, 3);
    func_00504F68(0xE0007, 0);
    func_00505DD0(0xE0000, 0xE0007);

    func_004A09E8(0xE0008);
    func_00504238(0xE0008, D_003D16F0[layout].x, D_003D16F0[layout].y + 0.04f);
    func_005058E0(0xE0008, 1.2f, 1.2f);
    func_00505040(0xE0008, 1);
    func_00504E68(0xE0008, 3, 3);
    func_00504F68(0xE0008, 0);
    func_005062D0(0xE0008, D_00307C58[player].text);
    func_00505DD0(0xE0000, 0xE0008);

    func_004A09E8(0xE0009);
    func_00504238(0xE0009, D_003D1718[layout].x, D_003D1718[layout].y);
    func_005058E0(0xE0009, 0.8f, 0.8f);
    func_00505040(0xE0009, 1);
    func_00504E68(0xE0009, 2, 3);
    func_00504F68(0xE0009, 0);
    func_00505DD0(0xE0000, 0xE0009);

    func_004A09E8(0xE000B);
    x = D_003D1718[layout].x;
    y = D_003D1718[layout].y + 0.04f;
    func_00504238(0xE000B, x + 0.1f, y);
    func_005058E0(0xE000B, 1.2f, 1.2f);
    func_00505040(0xE000B, 1);
    func_00504E68(0xE000B, 2, 3);
    func_00504F68(0xE000B, 0);
    func_005062D0(0xE000B, D_00307C58[player].right);
    func_00505DD0(0xE0000, 0xE000B);

    func_004A09E8(0xE000A);
    func_00504238(0xE000A, x, y);
    func_005058E0(0xE000A, 1.2f, 1.2f);
    func_00505040(0xE000A, 1);
    func_00504E68(0xE000A, 3, 3);
    func_00504F68(0xE000A, 0);
    func_005062D0(0xE000A, D_00307C58[player].left);
    func_00505DD0(0xE0000, 0xE000A);

    func_00430E80(0xE0002);
    base = D_003D1648[layout].y;
    func_00504238(0xE0002, D_003D1648[layout].x, base + 0.0f);
    func_005056C8(0xE0002, a, b, b, c);
    func_00505410(0xE0002, 0.0f);
    func_00505DD0(0xE0000, 0xE0002);
    func_004A06F8(0xE0003);
    func_00504238(0xE0003, D_003D1648[layout].x, base + 0.0f);
    func_00505328(0xE0003, 0x80969696);
    func_005048B8(0xE0003, 0.00390625f, 0.0052083205f);
    func_00505410(0xE0003, 0.0f);
    func_00505DD0(0xE0000, 0xE0003);
    func_004A0870(0xE0001);
    func_00504238(0xE0001, D_003D1648[layout].x, base);
    func_00504AA8(0xE0001, D_003D16B0[layout]);
    func_005058E0(0xE0001, D_003D1670[layout], 1.0f);
    func_00505328(0xE0001, 0x80D0D0D0);
    func_00505040(0xE0001, 1);
    func_005065F8(0xE0001, 1, 1);
    func_00505410(0xE0001, 0.0f);
    func_005066C0(0xE0001, 0x1000, D_00171DB8[0xBD] != 3);
    func_00505DD0(0xE0000, 0xE0001);

    func_00430E80(0xE0005);
    base = D_003D16C8[layout].y;
    func_00504238(0xE0005, D_003D16C8[layout].x, base + 0.0f);
    func_005056C8(0xE0005, a, b, b, c);
    func_00505410(0xE0005, 0.0f);
    func_00505DD0(0xE0000, 0xE0005);
    func_004A06F8(0xE0006);
    func_00504238(0xE0006, D_003D16C8[layout].x, base + 0.0f);
    func_00505328(0xE0006, 0x80969696);
    func_005048B8(0xE0006, 0.00390625f, 0.0052083205f);
    func_00505410(0xE0006, 0.0f);
    func_00505DD0(0xE0000, 0xE0006);
    func_004A0870(0xE0004);
    func_00504238(0xE0004, D_003D16C8[layout].x, base);
    func_00504AA8(0xE0004, D_003D16B0[layout]);
    func_005058E0(0xE0004, D_003D1670[layout], 1.0f);
    func_00505328(0xE0004, 0x80D0D0D0);
    func_005062D0(0xE0004, D_00307C58[player].label);
    func_00505040(0xE0004, 1);
    func_005065F8(0xE0004, 1, 1);
    func_00505410(0xE0004, 0.0f);
    func_005066C0(0xE0004, 0x1000, D_00171DB8[0xBD] != 3);
    func_00505DD0(0xE0000, 0xE0004);
    if (D_0021EE54 == 1) {
        f32 bottom;
        func_004A0870(0xE000C);
        func_00505040(0xE000C, 1);
        func_00505328(0xE000C, 0x80D0D0D0);
        func_00505410(0xE000C, 0.0f);
        func_005065F8(0xE000C, 1, 1);
        func_005066C0(0xE000C, 0x1000, 1);
        bottom = 0.9f;
        if (!D_0021EE54 && D_0021EE58 == 1)
            bottom -= 0.5f;
        func_00504238(0xE000C, 0.5f, bottom);
        func_00504AA8(0xE000C, D_003D1548[layout]);
        func_005058E0(0xE000C, D_003D1530[layout], 1.0f);
        func_00505DD0(0xE0000, 0xE000C);
    }
    func_00505B70(22, 0xE0000);
}
