#include "ui_object.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 image_index;
    f32 timer;
} IconFeedSlot;

extern s32 gui_element_set_image_index(s32 handle, u32 value);
extern IconFeedSlot hud_icon_feed[];
extern IconFeedSlot hud_player_icon_feeds[][5];
extern s32 hud_popup_shared_short[];
/* Keep the retail gp-relative load. The strong definition is in game/004A3848.c. */
s32 D_0021F678 __attribute__((weak)) = 0;

// Push arg1 into the message history (row arg0 in multiplayer), resend each slot with `gui_element_set_image_index` and set a 6.0 timer.
void hud_icon_feed_push(s32 arg0, s32 arg1)
{
    s32 j;

    hud_popup_shared_short[9] |= 4;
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
            hud_player_icon_feeds[arg0][j].image_index = hud_player_icon_feeds[arg0][j - 1].image_index;
            hud_player_icon_feeds[arg0][j].timer = hud_player_icon_feeds[arg0][j - 1].timer;
            gui_element_set_image_index(arg0 * 3 + 0xE0003 + j, hud_player_icon_feeds[arg0][j].image_index);
        }
        gui_element_set_image_index(arg0 * 3 + 0xE0003, arg1);
        hud_player_icon_feeds[arg0][0].image_index = arg1;
        hud_player_icon_feeds[arg0][0].timer = 6.0f;
    } else {
        for (j = 4; j > 0; j--) {
            hud_icon_feed[j].image_index = hud_icon_feed[j - 1].image_index;
            hud_icon_feed[j].timer = hud_icon_feed[j - 1].timer;
            gui_element_set_image_index(j + 0xE0003, hud_icon_feed[j].image_index);
        }
        gui_element_set_image_index(0xE0003, arg1);
        hud_icon_feed[0].image_index = arg1;
        hud_icon_feed[0].timer = 6.0f;
    }
}

#include "pal/player_slots.h"

extern s32 hud_popup_shared_short[];
extern s32 is_online_game, D_0021EE58;
extern u8 widescreen_enabled[];
extern const f32 hud_popup_shared_single_positions[5][2];
extern const f32 hud_popup_shared_row_positions[4][3][2];
extern const f32 hud_popup_shared_wide_row_positions[4][3][2];

extern s32 gui_page_add_text_box(u32);
extern s32 gui_page_add_text(u32);
extern s32 gui_page_add_element(u32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_apply_anim_frame(u32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_alpha(u32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_set_page_root_ntsc(s32, s32);
extern s32 gui_group_append_element(s32, u32);
extern s32 gui_text_box_set_layout(u32, s32, s32);
extern s32 gui_text_box_set_option(u32, s32, s32);

/* Construct the message display and select the slot layout for the active players. */
void hud_popup_shared_build_ui(void)
{
    s32 remaining;
    u8 **slot;
    f32 y, half;

    hud_popup_shared_short[2] = 0;
    hud_popup_shared_short[7] = 0;
    hud_popup_shared_short[9] = 0;
    for (remaining = PAL_PLAYER_SLOT_COUNT - 1, slot = hero_list; remaining >= 0; --remaining, ++slot) {
        u8 *player = *slot;
        if (player != NULL && player[0x266D] != 0) {
            ++D_0021F678;
        }
    }

    gui_context_select_pal(0xE0000);
    gui_page_add_text_box(0xE0002);
    gui_element_apply_anim_frame(0xE0002, 1);
    gui_element_set_color(0xE0002, 0x80D0D0D0U);
    gui_element_set_alpha(0xE0002, 0.0f);
    gui_text_box_set_layout(0xE0002, 1, 1);
    gui_text_box_set_option(0xE0002, 0x1000, 1);
    y = 0.9f;
    if (is_online_game == 0 && D_0021EE58 == 1) {
        y = 0.3999999761581421f;
    }
    half = 0.5f;
    gui_element_set_position(0xE0002, half, y);
    gui_element_set_size(0xE0002, 0.40625f, 1.0f);
    gui_group_append_element(0xE0000, 0xE0002);

    gui_page_add_text(0xE0001);
    gui_element_set_position(0xE0001, half, 0.47f);
    gui_element_set_flags(0xE0001, 0x40, 1);
    gui_element_set_visible(0xE0001, 0);
    gui_group_append_element(0xE0000, 0xE0001);

    if (D_0021F678 < 2) goto single;
    if (D_0021F678 != 2) goto general;
    if (widescreen_enabled[0] == 0) goto general;

    {
        s32 row;
        for (row = 0; row < 4; ++row) {
            const f32 (*position)[2] = hud_popup_shared_wide_row_positions[row];
            s32 rowBase = row + 0xE0003;
            s32 handle = (row << 1) + rowBase;
            s32 j;
            for (j = 2; j >= 0; --j, ++handle, ++position) {
                gui_page_add_element(handle);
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
            const f32 (*position)[2] = hud_popup_shared_row_positions[row];
            s32 rowBase = row + 0xE0003;
            s32 handle = (row << 1) + rowBase;
            s32 j;
            for (j = 2; j >= 0; --j, ++handle, ++position) {
                gui_page_add_element(handle);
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
        const f32 (*position)[2] = hud_popup_shared_single_positions;
        for (; i < 5; ++i, ++position) {
            s32 handle = i + handleBase;
            gui_page_add_element(handle);
            gui_element_set_position(handle, (*position)[0], (*position)[1]);
            gui_element_set_color(handle, 0x80D0D0D0U);
            gui_element_set_visible(handle, 0);
            gui_element_set_size(handle, 0.05f, 0.05f);
            gui_group_append_element(0xE0000, handle);
        }
    }
done:
    gui_set_page_root_ntsc(0x16, 0xE0000);
}
