#include "ui_object.h"
#include "names/game.h"
#include "names/game_data.h"


extern s32 D_307B30[];
extern u8 *hero_list[];
/* Keep the retail gp-relative load. The strong definition is in game/004A3848.c. */
s32 D_0021F678 __attribute__((weak)) = 0;
extern s32 is_online_game, D_0021EDD8;
extern u8 D_00171DEB[];
extern const f32 D_003D14F0[5][2];
extern const f32 D_003D1518[4][3][2];
extern const f32 D_003D1578[4][3][2];

extern s32 func_004A0870(u32);
extern s32 func_004A09E8(u32);
extern s32 func_00430E80(u32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_alpha(u32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 func_00505B70(s32, s32);
extern s32 gui_group_append_element(s32, u32);
extern s32 func_005065F8(u32, s32, s32);
extern s32 gui_text_box_set_option(u32, s32, s32);

/* Construct the message display and select the slot layout for the active players. */
void func_004A2EA8(void)
{
    s32 remaining;
    u8 **slot;
    f32 y, half;

    D_307B30[2] = 0;
    D_307B30[7] = 0;
    D_307B30[9] = 0;
    for (remaining = 10 - 1, slot = hero_list; remaining >= 0; --remaining, ++slot) {
        u8 *player = *slot;
        if (player != NULL && player[0x266D] != 0) {
            ++D_0021F678;
        }
    }

    func_00506B70(0xE0000);
    func_004A0870(0xE0002);
    gui_element_set_shadow(0xE0002, 1);
    gui_element_set_color(0xE0002, 0x80D0D0D0U);
    gui_element_set_alpha(0xE0002, 0.0f);
    func_005065F8(0xE0002, 1, 1);
    gui_text_box_set_option(0xE0002, 0x1000, 1);
    y = 0.9f;
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        y = 0.3999999761581421f;
    }
    half = 0.5f;
    gui_element_set_position(0xE0002, half, y);
    gui_element_set_size(0xE0002, 0.40625f, 1.0f);
    gui_group_append_element(0xE0000, 0xE0002);

    func_004A09E8(0xE0001);
    gui_element_set_position(0xE0001, half, 0.47f);
    gui_element_set_flags(0xE0001, 0x40, 1);
    gui_element_set_visible(0xE0001, 0);
    gui_group_append_element(0xE0000, 0xE0001);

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
                gui_element_set_position(handle, (*position)[0], (*position)[1]);
                gui_element_set_color(handle, 0x80D0D0D0U);
                gui_element_set_visible(handle, 0);
                gui_element_set_size(handle, 0.034375f, 0.05f);
                gui_group_append_element(0xE0000, handle);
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
                gui_element_set_position(handle, (*position)[0], (*position)[1]);
                gui_element_set_color(handle, 0x80D0D0D0U);
                gui_element_set_visible(handle, 0);
                gui_element_set_size(handle, 0.05f, 0.05f);
                gui_group_append_element(0xE0000, handle);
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
            gui_element_set_position(handle, (*position)[0], (*position)[1]);
            gui_element_set_color(handle, 0x80D0D0D0U);
            gui_element_set_visible(handle, 0);
            gui_element_set_size(handle, 0.05f, 0.05f);
            gui_group_append_element(0xE0000, handle);
        }
    }
done:
    func_00505B70(0x16, 0xE0000);
}
