#include "ui_object.h"
#include "names/pal/game.h"

extern s32 gui_sweep_step_pal(s32 *arg0);
extern s32 gui_layout_read_word(s32 *arg0);
extern f32 gui_layout_read_float(f32 *arg0);
extern s32 gui_layout_skip_string(u8 *arg0, u32 arg1);
extern u8 *gui_layout_load_actions(u8 *p, s32 base, s32 id, s32 flags);
extern s32 gui_element_set_anim(s32 id, s32 arg1);
extern s32 gui_element_set_visible_ntsc(u32 id, s32 enabled);
extern s32 gui_element_apply_anim_frame(u32 id, s32 enabled);
extern s32 gui_group_append_element_ntsc(u32 id, s32 amount);
extern s32 gui_text_box_set_layout(u32 id, s32 mask, s32 enabled);
extern s32 gui_text_box_create(s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 w, f32 u);

/* Creates a text box element from the layout data with its 32-byte font name, flags and
   visibility, loads its actions and attaches it to the parent; returns the next position. */
s32 gui_layout_load_text_box(s32 data, s32 id_base, s32 parent, s32 flags) {
    s32 flag;
    s32 p;
    s32 sp0;
    s32 name;
    s32 anim_index;
    s32 element_id;
    s32 s3;
    s32 visible;
    s32 element_flags;
    s32 temp;
    s32 h;
    s32 i;
    f32 f20;
    f32 f21;
    f32 f22;
    f32 f23;

    flag = flags & 1;
    sp0 = parent;
    p = data;
    if (flag != 0) {
        p = gui_layout_skip_string((u8 *)gui_layout_skip_string((u8 *)p, 0x1000), 0x1000);
    }
    temp = gui_layout_read_word((s32 *)p);
    p += 4;
    element_flags = temp;
    element_id = gui_layout_read_word((s32 *)p) + id_base;
    p += 4;
    f23 = gui_layout_read_float((f32 *)p);
    p += 4;
    f22 = gui_layout_read_float((f32 *)p);
    p += 4;
    f21 = gui_layout_read_float((f32 *)p);
    p += 4;
    f20 = gui_layout_read_float((f32 *)p);
    p += 4;
    anim_index = gui_sweep_step_pal((s32 *)p);
    p += 4;
    h = gui_layout_read_word((s32 *)p);
    visible = h != 0;
    p += 4;
    i = gui_layout_read_word((s32 *)p);
    p += 4;
    name = p;
    p = gui_layout_skip_string((u8 *)p, 0x20);
    gui_text_box_create(element_id, name, i, f23, f22, f21, f20, 1.0f);
    gui_element_set_anim(element_id, anim_index);
    for (s3 = 0; s3 < 32; s3++) {
        gui_element_set_flags(element_id, 1U << s3, element_flags & (1U << s3));
    }
    gui_element_set_visible_ntsc(element_id, visible);
    gui_element_set_alignment_by_id(element_id, 3, 3);
    gui_text_box_set_layout(element_id, 0, 0);
    gui_element_apply_anim_frame(element_id, 1);
    p = (s32)gui_layout_load_actions((u8 *)p, id_base, element_id, flags);
    if (flag != 0) {
        p = gui_layout_skip_string((u8 *)p, 0x1000);
    }
    gui_group_append_element_ntsc(sp0, element_id);
    return p;
}
