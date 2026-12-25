#include "common.h"
#include "names/game.h"

extern s32 func_00430E80(u32 key);
extern s32 func_00497810(u32 index);
extern s32 func_004A0870(u32 key);
extern s32 func_004A09E8(u32 key);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 func_00504840(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 func_00504AA8(u32 id, f32 amount);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 func_005065F8(u32 id, s32 mask, s32 enabled);
extern s32 gui_text_box_set_option(u32 id, s32 mask, s32 enabled);
extern s32 func_00506B70(u32 key);

typedef struct { f32 x; f32 y; } Type2;
extern Type2 D_003D13B8[];
extern f32 D_003D13E0[];

// Builds one selector row (a label, three pips below and three above) under the parent widget.
void func_0049F040(s32 parent, s32 index) {
    Type2 *pos = &D_003D13B8[func_00497810(index)];
    s32 style = func_00497810(index);
    u32 box;
    u32 box2;
    f32 width;
    f32 left;

    box = (index << 6) + 0x130002;
    func_00506B70(box);
    gui_element_set_visible(box, 0);
    { s32 i; for (i = 0; i < 3; i++) {
        u32 id = (index << 6) + 0x130005 + i * 2;
        func_00430E80(id);
        gui_element_set_color(id, 0x40202020);
        gui_element_set_shadow(id, 1);
        gui_group_append_element((index << 6) + 0x130002, id);
    } }
    {
        u32 label = (index << 6) + 0x130003;
        func_00430E80(label);
        gui_element_set_position(label, pos->x, pos->y);
        width = D_003D13E0[style];
        gui_element_set_size(label, width + 0.01953125f, 0.16442308f);
        gui_element_set_visible(label, 0);
        box2 = (index << 6) + 0x130002;
        gui_group_append_element(box2, label);
    }
    {
        u32 back = (index << 6) + 0x130004;
        func_004A0870(back);
        width *= 0.5f;
        left = -width;
        func_00504840(back, pos->x + left, pos->y + -0.075f, pos->x + width, pos->y + 0.075f);
        gui_element_set_color(back, 0x80D0D0D0);
        func_00504AA8(back, 1.0f);
        func_005065F8(back, 1, 1);
        gui_text_box_set_option(back, 0x1000, 1);
        gui_element_set_shadow(back, 1);
        gui_group_append_element(box2, back);
    }
    { s32 i; for (i = 0; i < 3; i++) {
        u32 id = (index << 6) + 0x130006 + i * 2;
        func_004A09E8(id);
        gui_element_set_shadow(id, 1);
        gui_element_set_color(id, 0x80D0D0D0);
        gui_group_append_element((index << 6) + 0x130002, id);
    } }
    gui_group_append_element(parent, (index << 6) + 0x130002);
}
