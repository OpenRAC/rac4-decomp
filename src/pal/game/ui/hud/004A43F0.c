#include "ui_object.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 unk0;
    f32 timer;
} Type1;

extern s32 func_00506590(s32 handle, u32 value);
extern Type1 D_00307A68[];
extern Type1 D_00307B90[][5];
extern s32 D_307B30[];
/* Keep the retail gp-relative load. The strong definition is in game/004A3848.c. */
s32 D_0021F678 __attribute__((weak)) = 0;

// Push arg1 into the message history (row arg0 in multiplayer), resend each slot with func_00506590 and set a 6.0 timer.
void func_004A43F0(s32 arg0, s32 arg1)
{
    s32 j;

    D_307B30[9] |= 4;
    if (D_0021F678 >= 2) {
        if (D_0021F678 == 2) {
            if (arg0 == 1) {
                arg0 = 2;
            }
        }
        if (D_0021F678 == 3) {
            if (arg0 == 1) {
                arg0 = 2;
            } else if (arg0 == 2) {
                arg0 = 3;
            }
        }
        for (j = 2; j > 0; j--) {
            D_00307B90[arg0][j].unk0 = D_00307B90[arg0][j - 1].unk0;
            D_00307B90[arg0][j].timer = D_00307B90[arg0][j - 1].timer;
            func_00506590(arg0 * 3 + 0xE0003 + j, D_00307B90[arg0][j].unk0);
        }
        func_00506590(arg0 * 3 + 0xE0003, arg1);
        D_00307B90[arg0][0].unk0 = arg1;
        D_00307B90[arg0][0].timer = 6.0f;
    } else {
        for (j = 4; j > 0; j--) {
            D_00307A68[j].unk0 = D_00307A68[j - 1].unk0;
            D_00307A68[j].timer = D_00307A68[j - 1].timer;
            func_00506590(j + 0xE0003, D_00307A68[j].unk0);
        }
        func_00506590(0xE0003, arg1);
        D_00307A68[0].unk0 = arg1;
        D_00307A68[0].timer = 6.0f;
    }
}

#include "pal/player_slots.h"

extern s32 D_307B30[];
extern s32 is_online_game, D_0021EE58;
extern u8 D_00171E6B[];
extern const f32 D_003D1560[5][2];
extern const f32 D_003D1588[4][3][2];
extern const f32 D_003D15E8[4][3][2];

extern s32 func_004A15A8(u32);
extern s32 func_004A1720(u32);
extern s32 func_00431308(u32);
extern s32 func_005052D0(s32, f32, f32);
extern s32 func_00506000(s32, s32);
extern s32 func_00505040(u32, s32);
extern s32 func_005063C0(s32, u32);
extern s32 gui_element_set_alpha(u32, f32);
extern s32 func_00506978(s32, f32, f32);
extern s32 func_00505B70(s32, s32);
extern s32 func_00506E68(s32, u32);
extern s32 func_005065F8(u32, s32, s32);
extern s32 gui_text_box_set_option(u32, s32, s32);

/* Construct the message display and select the slot layout for the active players. */
void func_004A3C08(void)
{
    s32 remaining;
    u8 **slot;
    f32 y, half;

    D_307B30[2] = 0;
    D_307B30[7] = 0;
    D_307B30[9] = 0;
    for (remaining = PAL_PLAYER_SLOT_COUNT - 1, slot = hero_list; remaining >= 0; --remaining, ++slot) {
        u8 *player = *slot;
        if (player != NULL && player[0x266D] != 0) {
            ++D_0021F678;
        }
    }

    func_00506B70(0xE0000);
    func_004A15A8(0xE0002);
    func_00505040(0xE0002, 1);
    func_005063C0(0xE0002, 0x80D0D0D0U);
    gui_element_set_alpha(0xE0002, 0.0f);
    func_005065F8(0xE0002, 1, 1);
    gui_text_box_set_option(0xE0002, 0x1000, 1);
    y = 0.9f;
    if (is_online_game == 0 && D_0021EE58 == 1) {
        y = 0.3999999761581421f;
    }
    half = 0.5f;
    func_005052D0(0xE0002, half, y);
    func_00506978(0xE0002, 0.40625f, 1.0f);
    func_00506E68(0xE0000, 0xE0002);

    func_004A1720(0xE0001);
    func_005052D0(0xE0001, half, 0.47f);
    gui_element_set_flags(0xE0001, 0x40, 1);
    func_00506000(0xE0001, 0);
    func_00506E68(0xE0000, 0xE0001);

    if (D_0021F678 < 2) goto single;
    if (D_0021F678 != 2) goto general;
    if (D_00171E6B[0] == 0) goto general;

    {
        s32 row;
        for (row = 0; row < 4; ++row) {
            const f32 (*position)[2] = D_003D15E8[row];
            s32 rowBase = row + 0xE0003;
            s32 handle = (row << 1) + rowBase;
            s32 j;
            for (j = 2; j >= 0; --j, ++handle, ++position) {
                func_00431308(handle);
                func_005052D0(handle, (*position)[0], (*position)[1]);
                func_005063C0(handle, 0x80D0D0D0U);
                func_00506000(handle, 0);
                func_00506978(handle, 0.034375f, 0.05f);
                func_00506E68(0xE0000, handle);
            }
        }
    }
    goto done;

general:
    {
        s32 row;
        for (row = 0; row < 4; ++row) {
            const f32 (*position)[2] = D_003D1588[row];
            s32 rowBase = row + 0xE0003;
            s32 handle = (row << 1) + rowBase;
            s32 j;
            for (j = 2; j >= 0; --j, ++handle, ++position) {
                func_00431308(handle);
                func_005052D0(handle, (*position)[0], (*position)[1]);
                func_005063C0(handle, 0x80D0D0D0U);
                func_00506000(handle, 0);
                func_00506978(handle, 0.05f, 0.05f);
                func_00506E68(0xE0000, handle);
            }
        }
    }
    goto done;

single:
    {
        s32 i = 0;
        s32 handleBase = 0xE0003;
        const f32 (*position)[2] = D_003D1560;
        for (; i < 5; ++i, ++position) {
            s32 handle = i + handleBase;
            func_00431308(handle);
            func_005052D0(handle, (*position)[0], (*position)[1]);
            func_005063C0(handle, 0x80D0D0D0U);
            func_00506000(handle, 0);
            func_00506978(handle, 0.05f, 0.05f);
            func_00506E68(0xE0000, handle);
        }
    }
done:
    func_00505B70(0x16, 0xE0000);
}
