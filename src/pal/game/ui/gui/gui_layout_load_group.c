#include "common.h"
#include "names/pal/game.h"

extern const u8 *gui_layout_skip_string_pal(const u8 *stream, u32 limit);
extern u32 gui_layout_read_word_pal(const u8 *stream);
extern u32 gui_layout_read_int(const u8 *stream);
extern f32 gui_layout_read_float_pal(const u8 *stream);
extern s32 gui_group_create(u32 handle);
extern s32 gui_element_set_anim_pal(u32 handle, u32 color);
extern s32 gui_element_set_flags_pal(u32 handle, u32 mask, u32 value);
extern s32 gui_element_set_visible(u32 handle, s32 visible);
extern void gui_set_page_root(s32 type, u32 handle);
extern s32 gui_group_append_element(s32 parent, u32 child);
extern s32 gui_element_set_position(u32 handle, f32 x, f32 y);
extern s32 gui_element_set_size(u32 handle, f32 x, f32 y);
extern const u8 *gui_layout_load_children(const u8 *stream, s32 stopAtMarker, u32 root,
                               u32 base, u32 parent, u32 flags, s32 attach);
extern const u8 *gui_layout_load_actions_pal(const u8 *stream, u32 base, u32 parent, u32 flags);

/* Creates a container element from the layout data with its id, position, size, visibility and
   flags, attaches it to a root slot or a parent, then loads its children and actions; returns
   the next position. */
const u8 *gui_layout_load_group(const u8 *data, s32 is_root, u32 id_base, u32 parent, u32 flags, s32 attach)
{
    u32 mask;
    u32 element_id;
    f32 x, y, width, height;
    u32 anim_index;
    s32 visible;
    s32 bit;

    if (flags & 1) {
        data = gui_layout_skip_string_pal(data, 0x1000);
        data = gui_layout_skip_string_pal(data, 0x1000);
    }
    mask = gui_layout_read_word_pal(data);
    data += 4;
    element_id = gui_layout_read_word_pal(data) + id_base;
    data += 4;
    x = gui_layout_read_float_pal(data);
    data += 4;
    y = gui_layout_read_float_pal(data);
    data += 4;
    width = gui_layout_read_float_pal(data);
    data += 4;
    height = gui_layout_read_float_pal(data);
    data += 4;
    anim_index = gui_layout_read_int(data);
    data += 4;
    visible = gui_layout_read_word_pal(data) != 0;
    data += 4;
    gui_group_create(element_id);
    gui_element_set_anim_pal(element_id, anim_index);
    for (bit = 0; bit < 8; ++bit) {
        u32 flag = 1u << bit;
        gui_element_set_flags_pal(element_id, flag, mask & flag);
    }
    gui_element_set_visible(element_id, visible);
    if (attach) {
        if (is_root) {
            gui_set_page_root(parent, element_id);
        } else {
            gui_group_append_element(parent, element_id);
        }
    }
    gui_element_set_position(element_id, x, y);
    gui_element_set_size(element_id, width, height);
    data = gui_layout_load_children(data, 0, 0, id_base, element_id, flags, 1);
    data = gui_layout_load_actions_pal(data, id_base, element_id, flags);
    if (!is_root) {
        data = gui_layout_skip_string_pal(data, 0x1000);
    }
    return data;
}
