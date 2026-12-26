#include "ui_object.h"
#include "names/game.h"
extern s32 gui_layout_read_int(u8 *arg0);
extern s32 gui_layout_read_word(u8 *arg0);
extern f32 gui_layout_read_float(u8 *arg0);
extern u8 *gui_layout_skip_string(u8 *arg0, u32 arg1);
extern u8 *gui_layout_load_actions(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 gui_element_set_anim(s32 id, s32 arg1);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 gui_text_create(s32 a, u8 *b, s32 c, f32 x, f32 y, f32 z, f32 w);

/* Creates a text element from the layout data with its 32-byte font name, color, flags and
   shadow, loads its actions and attaches it to the parent; returns the next position. */
u8 *gui_layout_load_text(u8 *stream, s32 id_base, s32 parent, u32 flags)
{
    s32 aligned = flags & 1;
    u32 mask;
    s32 id;
    f32 x, y, z, w;
    s32 anim_index;
    s32 visible;
    s32 color;
    s32 i;
    u8 *next;
    u8 *p = stream;

    if (aligned) {
        p = gui_layout_skip_string(gui_layout_skip_string(stream, 0x1000), 0x1000);
    }
    mask = gui_layout_read_word(p);
    p += 4;
    id = gui_layout_read_word(p) + id_base;
    p += 4;
    x = gui_layout_read_float(p);
    p += 4;
    y = gui_layout_read_float(p);
    p += 8;
    z = gui_layout_read_float(p);
    p += 4;
    w = gui_layout_read_float(p);
    p += 4;
    anim_index = gui_layout_read_int(p);
    p += 4;
    visible = gui_layout_read_word(p) != 0;
    p += 4;
    color = gui_layout_read_word(p);
    p += 4;
    next = p;
    p = gui_layout_skip_string(p, 0x20);
    gui_text_create(id, next, color, x, y, z, w);
    gui_element_set_anim(id, anim_index);
    for (i = 0; i < 32; i++) {
        gui_element_set_flags(id, 1U << i, mask & (1U << i));
    }
    gui_element_set_visible(id, visible);
    gui_element_set_shadow(id, 1);
    p = gui_layout_load_actions(p, id_base, id, flags);
    if (aligned) {
        p = gui_layout_skip_string(p, 0x1000);
    }
    gui_group_append_element(parent, id);
    return p;
}
