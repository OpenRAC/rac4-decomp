#include "common.h"

#include "ui_object.h"
#include "names/game.h"

extern s32 func_00502440(s32 *arg0);
extern s32 func_00502448(s32 *arg0);
extern f32 func_00502450(f32 *arg0);
extern s32 func_00502478(u8 *arg0, u32 arg1);
extern u8 *func_005033D0(u8 *p, s32 base, s32 id, s32 flags);
extern s32 gui_element_set_anim(s32 id, s32 arg1);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 func_005065F8(u32 id, s32 mask, s32 enabled);
extern s32 gui_text_box_create(s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 w, f32 u);

/* Creates a text box element from the layout data with its 32-byte font name, flags and
   visibility, loads its actions and attaches it to the parent; returns the next position. */
s32 func_00502DB8(s32 data, s32 id_base, s32 parent, s32 flags) {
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
        p = func_00502478((u8 *)func_00502478((u8 *)p, 0x1000), 0x1000);
    }
    temp = func_00502448((s32 *)p);
    p += 4;
    element_flags = temp;
    element_id = func_00502448((s32 *)p) + id_base;
    p += 4;
    f23 = func_00502450((f32 *)p);
    p += 4;
    f22 = func_00502450((f32 *)p);
    p += 4;
    f21 = func_00502450((f32 *)p);
    p += 4;
    f20 = func_00502450((f32 *)p);
    p += 4;
    anim_index = func_00502440((s32 *)p);
    p += 4;
    h = func_00502448((s32 *)p);
    visible = h != 0;
    p += 4;
    i = func_00502448((s32 *)p);
    p += 4;
    name = p;
    p = func_00502478((u8 *)p, 0x20);
    gui_text_box_create(element_id, name, i, f23, f22, f21, f20, 1.0f);
    gui_element_set_anim(element_id, anim_index);
    for (s3 = 0; s3 < 32; s3++) {
        gui_element_set_flags(element_id, 1U << s3, element_flags & (1U << s3));
    }
    gui_element_set_visible(element_id, visible);
    func_00504E68(element_id, 3, 3);
    func_005065F8(element_id, 0, 0);
    gui_element_set_shadow(element_id, 1);
    p = (s32)func_005033D0((u8 *)p, id_base, element_id, flags);
    if (flag != 0) {
        p = func_00502478((u8 *)p, 0x1000);
    }
    gui_group_append_element(sp0, element_id);
    return p;
}
