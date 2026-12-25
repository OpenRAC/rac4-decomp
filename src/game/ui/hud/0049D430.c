#include "common.h"

#include "ui_object.h"
#include "names/game.h"

extern s32 gui_element_set_visible(u32, s32);
extern s32 func_005065D8(u32, s32);
extern s32 gui_group_set_flag(u32, s32, s32);
extern s32 func_00430E80(u32);
extern s32 gui_element_set_size(u32, f32, f32);
extern s32 func_00504B90(u32, f32);
extern s32 gui_group_append_element(u32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 func_004964F0(void);
extern s32 func_00502940(s32, s32, s32, s32, s32, s32);

/* The handle of widget n in row i of a slot's panel. */
static __inline__ s32 widget(s32 slot, s32 i, s32 n)
{
    return ((u32)slot << 12) + (i << 8) + n + 0x110000;
}

/* The handle in a slot's panel for the base handle n. */
static __inline__ s32 panel(s32 slot, s32 n)
{
    return ((u32)slot << 12) + n;
}

/* Builds the two rows of a slot's panel below the parent: a frame of four turned corner pieces, eight tinted labels
   and two icons in each row. */
s32 func_0049D430(s32 parent, s32 slot)
{
    s32 i;

    func_00506B70(panel(slot, 0x110001));
    for (i = 0; i < 2; i++) {
        func_00506B70(widget(slot, i, 2));
        gui_element_set_visible(widget(slot, i, 2), 0);
        func_00506B70(widget(slot, i, 3));
        func_005065D8(widget(slot, i, 3), 1);
        gui_group_set_flag(widget(slot, i, 3), 8, 1);
        func_00506B70(widget(slot, i, 4));
        gui_group_set_flag(widget(slot, i, 4), 2, 1);
        func_00430E80(widget(slot, i, 5));
        gui_element_set_size(widget(slot, i, 5), 0.02f, 0.02f * 5.0f);
        func_00504B90(widget(slot, i, 5), -0.785398f);
        gui_group_append_element(widget(slot, i, 4), widget(slot, i, 5));
        func_00430E80(widget(slot, i, 6));
        gui_element_set_size(widget(slot, i, 6), 0.02f, 0.02f * 5.0f);
        func_00504B90(widget(slot, i, 6), 0.785398f);
        gui_group_append_element(widget(slot, i, 4), widget(slot, i, 6));
        func_00430E80(widget(slot, i, 7));
        gui_element_set_size(widget(slot, i, 7), 0.02f, 0.02f * 5.0f);
        func_00504B90(widget(slot, i, 7), 0.785398f);
        gui_group_append_element(widget(slot, i, 4), widget(slot, i, 7));
        func_00430E80(widget(slot, i, 8));
        gui_element_set_size(widget(slot, i, 8), 0.02f, 0.02f * 5.0f);
        func_00504B90(widget(slot, i, 8), -0.785398f);
        gui_group_append_element(widget(slot, i, 4), widget(slot, i, 8));
        gui_group_append_element(widget(slot, i, 3), widget(slot, i, 4));
        func_00430E80(widget(slot, i, 9));
        gui_group_append_element(widget(slot, i, 3), widget(slot, i, 9));
        gui_group_append_element(widget(slot, i, 2), widget(slot, i, 3));
        func_00430E80(widget(slot, i, 0xC));
        gui_element_set_shadow(widget(slot, i, 0xC), 1);
        gui_element_set_color(widget(slot, i, 0xC), 0x80808080);
        gui_group_append_element(widget(slot, i, 2), widget(slot, i, 0xC));
        func_00430E80(widget(slot, i, 0xD));
        gui_element_set_shadow(widget(slot, i, 0xD), 1);
        gui_element_set_color(widget(slot, i, 0xD), 0x80808080);
        gui_group_append_element(widget(slot, i, 2), widget(slot, i, 0xD));
        func_00430E80(widget(slot, i, 0xA));
        gui_element_set_shadow(widget(slot, i, 0xA), 1);
        gui_element_set_color(widget(slot, i, 0xA), 0x80808080);
        gui_group_append_element(widget(slot, i, 2), widget(slot, i, 0xA));
        func_00430E80(widget(slot, i, 0xB));
        gui_element_set_shadow(widget(slot, i, 0xB), 1);
        gui_element_set_color(widget(slot, i, 0xB), 0x80808080);
        gui_group_append_element(widget(slot, i, 2), widget(slot, i, 0xB));
        func_00430E80(widget(slot, i, 0x10));
        gui_element_set_color(widget(slot, i, 0x10), 0x8009098E);
        gui_group_append_element(widget(slot, i, 2), widget(slot, i, 0x10));
        func_00430E80(widget(slot, i, 0x11));
        gui_element_set_color(widget(slot, i, 0x11), 0x8009098E);
        gui_group_append_element(widget(slot, i, 2), widget(slot, i, 0x11));
        func_00430E80(widget(slot, i, 0xE));
        gui_element_set_color(widget(slot, i, 0xE), 0x8009098E);
        gui_group_append_element(widget(slot, i, 2), widget(slot, i, 0xE));
        func_00430E80(widget(slot, i, 0xF));
        gui_element_set_color(widget(slot, i, 0xF), 0x8009098E);
        gui_group_append_element(widget(slot, i, 2), widget(slot, i, 0xF));
        func_00502940(func_004964F0(), 0, 0, 1, 0, widget(slot, i, 0x12));
        gui_group_append_element(widget(slot, i, 2), widget(slot, i, 0x12));
        func_00502940(func_004964F0(), 0, 1, 1, 0, widget(slot, i, 0x33));
        gui_group_append_element(widget(slot, i, 2), widget(slot, i, 0x33));
        gui_group_append_element(panel(slot, 0x110001), widget(slot, i, 2));
    }
    return gui_group_append_element(parent, panel(slot, 0x110001));
}
