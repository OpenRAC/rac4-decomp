/* cflags: -mno-split-addresses */
#include "ui_object.h"
#include "names/game.h"

extern s32 gui_layout_read_int(s32 *arg0);
extern s32 gui_layout_read_word(s32 *arg0);
extern f32 gui_layout_read_float(f32 *arg0);
extern s32 gui_layout_skip_string(u8 *arg0, u32 arg1);
extern u8 *gui_layout_load_actions(u8 *p, s32 base, s32 id, s32 flags);
extern s32 gui_element_set_anim(s32 id, s32 arg1);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern void gui_image_create(s32 arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);

/* Creates a sprite element from the layout data with its flags and visibility, loads its actions
   and attaches it to the parent; returns the next position. */
s32 gui_layout_load_sprite(s32 data, s32 id_base, s32 parent, s32 flags) {
    s32 flag;
    s32 p;
    s32 sp0;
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
    anim_index = gui_layout_read_int((s32 *)p);
    p += 4;
    h = gui_layout_read_word((s32 *)p);
    visible = h != 0;
    p += 4;
    i = gui_layout_read_word((s32 *)p);
    p += 4;
    gui_image_create(element_id, i, 0, f23, f22, f21, f20);
    gui_element_set_anim(element_id, anim_index);
    for (s3 = 0; s3 < 8; s3++) {
        gui_element_set_flags(element_id, 1U << s3, element_flags & (1U << s3));
    }
    gui_element_set_visible(element_id, visible);
    gui_element_set_alignment_by_id(element_id, 3, 3);
    p = (s32)gui_layout_load_actions((u8 *)p, id_base, element_id, flags);
    if (flag != 0) {
        p = gui_layout_skip_string((u8 *)p, 0x1000);
    }
    gui_group_append_element(sp0, element_id);
    return p;
}
