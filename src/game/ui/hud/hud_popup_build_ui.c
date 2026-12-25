/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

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

extern State hud_popups[];
extern s32 is_online_game, D_0021EDD8;
extern Position D_003D1680[], D_003D16A8[], D_003D15D8[], D_003D1658[];
extern f32 D_003D1640[], D_003D1600[], D_003D14D8[], D_003D14C0[];
extern s32 gui_context_current(void);
extern s32 func_00496B88(s32);
extern u32 func_004989C0(s32, s32);
extern s32 func_00506B70(u32);
extern s32 func_004A09E8(u32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(u32, f32, f32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 func_00504E68(s32, s32, s32);
extern s32 gui_element_set_visible(u32, s32);
extern s32 gui_group_append_element(u32, s32);
extern s32 gui_element_set_text(s32, const char *);
extern s32 func_00430E80(u32);
extern s32 gui_element_set_corner_colors(s32, s32, s32, s32, s32);
extern s32 gui_element_set_alpha(u32, f32);
extern s32 func_004A06F8(u32);
extern s32 gui_element_set_color(s32, u32);
extern s32 func_005048B8(s32, f32, f32);
extern s32 func_004A0870(u32);
extern s32 func_00504AA8(u32, f32);
extern s32 func_005065F8(u32, s32, s32);
extern s32 gui_text_box_set_option(u32, s32, s32);
extern s32 func_00505B70(s32, s32);

/* Builds the current player's popup widgets (message box, timer lines, side labels and prompt)
   under UI group 0xE, positioned for the screen layout. */
void hud_popup_build_ui(void)
{
    s32 player = gui_context_current();
    s32 layout = func_00496B88(player);
    State *state = &hud_popups[player];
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
    gui_element_set_position(0xE0007, D_003D1680[layout].x, D_003D1680[layout].y);
    gui_element_set_size(0xE0007, 0.8f, 0.8f);
    gui_element_set_shadow(0xE0007, 1);
    func_00504E68(0xE0007, 3, 3);
    gui_element_set_visible(0xE0007, 0);
    gui_group_append_element(0xE0000, 0xE0007);

    func_004A09E8(0xE0008);
    gui_element_set_position(0xE0008, D_003D1680[layout].x, D_003D1680[layout].y + 0.04f);
    gui_element_set_size(0xE0008, 1.2f, 1.2f);
    gui_element_set_shadow(0xE0008, 1);
    func_00504E68(0xE0008, 3, 3);
    gui_element_set_visible(0xE0008, 0);
    gui_element_set_text(0xE0008, hud_popups[player].text);
    gui_group_append_element(0xE0000, 0xE0008);

    func_004A09E8(0xE0009);
    gui_element_set_position(0xE0009, D_003D16A8[layout].x, D_003D16A8[layout].y);
    gui_element_set_size(0xE0009, 0.8f, 0.8f);
    gui_element_set_shadow(0xE0009, 1);
    func_00504E68(0xE0009, 2, 3);
    gui_element_set_visible(0xE0009, 0);
    gui_group_append_element(0xE0000, 0xE0009);

    func_004A09E8(0xE000B);
    x = D_003D16A8[layout].x;
    y = D_003D16A8[layout].y + 0.04f;
    gui_element_set_position(0xE000B, x + 0.1f, y);
    gui_element_set_size(0xE000B, 1.2f, 1.2f);
    gui_element_set_shadow(0xE000B, 1);
    func_00504E68(0xE000B, 2, 3);
    gui_element_set_visible(0xE000B, 0);
    gui_element_set_text(0xE000B, hud_popups[player].right);
    gui_group_append_element(0xE0000, 0xE000B);

    func_004A09E8(0xE000A);
    gui_element_set_position(0xE000A, x, y);
    gui_element_set_size(0xE000A, 1.2f, 1.2f);
    gui_element_set_shadow(0xE000A, 1);
    func_00504E68(0xE000A, 3, 3);
    gui_element_set_visible(0xE000A, 0);
    gui_element_set_text(0xE000A, hud_popups[player].left);
    gui_group_append_element(0xE0000, 0xE000A);

    func_00430E80(0xE0002);
    base = D_003D15D8[layout].y;
    gui_element_set_position(0xE0002, D_003D15D8[layout].x, base + 0.0f);
    gui_element_set_corner_colors(0xE0002, a, b, b, c);
    gui_element_set_alpha(0xE0002, 0.0f);
    gui_group_append_element(0xE0000, 0xE0002);
    func_004A06F8(0xE0003);
    gui_element_set_position(0xE0003, D_003D15D8[layout].x, base + 0.0f);
    gui_element_set_color(0xE0003, 0x80969696);
    func_005048B8(0xE0003, 0.00390625f, 0.0052083205f);
    gui_element_set_alpha(0xE0003, 0.0f);
    gui_group_append_element(0xE0000, 0xE0003);
    func_004A0870(0xE0001);
    gui_element_set_position(0xE0001, D_003D15D8[layout].x, base);
    func_00504AA8(0xE0001, D_003D1640[layout]);
    gui_element_set_size(0xE0001, D_003D1600[layout], 1.0f);
    gui_element_set_color(0xE0001, 0x80D0D0D0);
    gui_element_set_shadow(0xE0001, 1);
    func_005065F8(0xE0001, 1, 1);
    gui_element_set_alpha(0xE0001, 0.0f);
    gui_text_box_set_option(0xE0001, 0x1000, 1);
    gui_group_append_element(0xE0000, 0xE0001);

    func_00430E80(0xE0005);
    base = D_003D1658[layout].y;
    gui_element_set_position(0xE0005, D_003D1658[layout].x, base + 0.0f);
    gui_element_set_corner_colors(0xE0005, a, b, b, c);
    gui_element_set_alpha(0xE0005, 0.0f);
    gui_group_append_element(0xE0000, 0xE0005);
    func_004A06F8(0xE0006);
    gui_element_set_position(0xE0006, D_003D1658[layout].x, base + 0.0f);
    gui_element_set_color(0xE0006, 0x80969696);
    func_005048B8(0xE0006, 0.00390625f, 0.0052083205f);
    gui_element_set_alpha(0xE0006, 0.0f);
    gui_group_append_element(0xE0000, 0xE0006);
    func_004A0870(0xE0004);
    gui_element_set_position(0xE0004, D_003D1658[layout].x, base);
    func_00504AA8(0xE0004, D_003D1640[layout]);
    gui_element_set_size(0xE0004, D_003D1600[layout], 1.0f);
    gui_element_set_color(0xE0004, 0x80D0D0D0);
    gui_element_set_text(0xE0004, hud_popups[player].label);
    gui_element_set_shadow(0xE0004, 1);
    func_005065F8(0xE0004, 1, 1);
    gui_element_set_alpha(0xE0004, 0.0f);
    gui_text_box_set_option(0xE0004, 0x1000, 1);
    gui_group_append_element(0xE0000, 0xE0004);
    if (is_online_game == 1) {
        f32 bottom;
        func_004A0870(0xE000C);
        gui_element_set_shadow(0xE000C, 1);
        gui_element_set_color(0xE000C, 0x80D0D0D0);
        gui_element_set_alpha(0xE000C, 0.0f);
        func_005065F8(0xE000C, 1, 1);
        gui_text_box_set_option(0xE000C, 0x1000, 1);
        bottom = 0.9f;
        if (!is_online_game && D_0021EDD8 == 1)
            bottom -= 0.5f;
        gui_element_set_position(0xE000C, 0.5f, bottom);
        func_00504AA8(0xE000C, D_003D14D8[layout]);
        gui_element_set_size(0xE000C, D_003D14C0[layout], 1.0f);
        gui_group_append_element(0xE0000, 0xE000C);
    }
    func_00505B70(22, 0xE0000);
}

