/* PAL version of func_00502A88: an element at x 6.5 is moved to y 7.1835. */
#include "ui_object.h"
#include "names/pal/game.h"

extern s32 gui_layout_read_int(u8 *arg0);
extern s32 gui_layout_read_word(u8 *arg0);
extern f32 gui_layout_read_float(u8 *arg0);
extern u8 gui_layout_read_byte(u8 *arg0);
extern u16 gui_layout_read_half(u8 *arg0);
extern u8 *gui_layout_skip_string(u8 *arg0, u32 arg1);
extern u8 *gui_layout_load_actions(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 gui_element_set_anim(s32 id, s32 arg1);
extern void gui_element_set_visible_ntsc(s32, s32);
extern s32 gui_element_set_sprite(s32 handle, u8 *a, s32 b);
extern s32 gui_group_append_element_ntsc(u32 id, s32 amount);
extern s32 gui_sprite_create(u32 id, s32 option, u32 color, f32 x, f32 y, f32 width, f32 height, f32 amount);

/* Creates a model element from the layout data, relocates its four mesh pointers on first use,
   skips the mesh, loads its actions and attaches it to the parent; returns the next position. */
u8 *gui_layout_load_model(u8 *stream, s32 id_base, s32 parent, u32 flags)
{
    s32 aligned = flags & 1;
    u32 mask;
    s32 id;
    f32 x, y, z, w;
    s32 anim_index;
    s32 visible;
    s32 c;
    s32 i;
    s32 pad;
    u8 bits;
    u16 vertex_count;
    u16 index_count;
    u8 index_type;
    u16 vertex_words;
    s32 pitch;
    s32 pitch2;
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
    p += 4;
    z = gui_layout_read_float(p);
    p += 4;
    w = gui_layout_read_float(p);
    p += 4;
    anim_index = gui_layout_read_int(p);
    p += 4;
    visible = gui_layout_read_word(p) != 0;
    p += 4;
    c = gui_layout_read_word(p);
    p += 4;
    if (x == 6.5f) {
        y = 7.1835f;
    }
    gui_sprite_create(id, 0, c, x, y, z, w, 0.0f);
    gui_element_set_anim(id, anim_index);
    gui_element_set_alignment_by_id(id, 3, 3);
    gui_element_set_sprite(id, p, 0);
    for (i = 0; i < 8; i++) {
        gui_element_set_flags(id, 1U << i, mask & (1U << i));
    }
    gui_element_set_visible_ntsc(id, visible);
    bits = gui_layout_read_byte(p + 0x15);
    if (!((bits >> 1) & 1)) {
        p[0x15] = bits | 2;
        *(u8 **)p = p + gui_layout_read_word(p);
        p += 4;
        *(u8 **)p = p + gui_layout_read_word(p);
        p += 4;
        *(u8 **)p = p + gui_layout_read_word(p);
        p += 4;
        *(u8 **)p = p + gui_layout_read_word(p);
        p += 4;
    } else {
        p += 16;
    }
    vertex_count = gui_layout_read_half(p);
    p += 2;
    index_count = gui_layout_read_half(p);
    p += 2;
    index_type = gui_layout_read_byte(p);
    p += 2;
    vertex_words = gui_layout_read_half(p);
    p += 10;
    switch (index_type) {
    case 0:
        pitch = vertex_words * 4;
        p += vertex_count * pitch + index_count * 4;
        break;
    case 1:
        pitch2 = vertex_words * 4;
        p += vertex_count * pitch2 + index_count * 2;
        for (pad = 0; pad < (index_count * 2) % 4; pad++) {
            p++;
        }
        break;
    }
    p = gui_layout_load_actions(p, id_base, id, flags);
    if (aligned) {
        p = gui_layout_skip_string(p, 0x1000);
    }
    gui_group_append_element_ntsc(parent, id);
    return p;
}
