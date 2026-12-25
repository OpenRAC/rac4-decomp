#include "ui_object.h"
#include "names/game.h"

extern const u8 *func_00502478(const u8 *stream, u32 limit);
extern u32 func_00502448(const u8 *stream);
extern u32 func_00502440(const u8 *stream);
extern f32 func_00502450(const u8 *stream);
extern s32 gui_element_set_anim(u32 handle, u32 color);
extern s32 gui_element_set_visible(u32 handle, s32 visible);
extern void func_00505B70(s32 type, u32 handle);
extern s32 gui_group_append_element(s32 parent, u32 child);
extern s32 gui_element_set_position(u32 handle, f32 x, f32 y);
extern s32 gui_element_set_size(u32 handle, f32 x, f32 y);
extern const u8 *func_00503708(const u8 *stream, s32 stopAtMarker, u32 root,
                               u32 base, u32 parent, u32 flags, s32 attach);
extern const u8 *func_005033D0(const u8 *stream, u32 base, u32 parent, u32 flags);

/* Creates a container element from the layout data with its id, position, size, visibility and
   flags, attaches it to a root slot or a parent, then loads its children and actions; returns
   the next position. */
const u8 *func_00502510(const u8 *data, s32 is_root, u32 id_base, u32 parent, u32 flags, s32 attach)
{
    u32 mask;
    u32 element_id;
    f32 x, y, width, height;
    u32 anim_index;
    s32 visible;
    s32 bit;

    if (flags & 1) {
        data = func_00502478(data, 0x1000);
        data = func_00502478(data, 0x1000);
    }
    mask = func_00502448(data);
    data += 4;
    element_id = func_00502448(data) + id_base;
    data += 4;
    x = func_00502450(data);
    data += 4;
    y = func_00502450(data);
    data += 4;
    width = func_00502450(data);
    data += 4;
    height = func_00502450(data);
    data += 4;
    anim_index = func_00502440(data);
    data += 4;
    visible = func_00502448(data) != 0;
    data += 4;
    func_00506B70(element_id);
    gui_element_set_anim(element_id, anim_index);
    for (bit = 0; bit < 8; ++bit) {
        u32 flag = 1u << bit;
        gui_element_set_flags(element_id, flag, mask & flag);
    }
    gui_element_set_visible(element_id, visible);
    if (attach) {
        if (is_root) {
            func_00505B70(parent, element_id);
        } else {
            gui_group_append_element(parent, element_id);
        }
    }
    gui_element_set_position(element_id, x, y);
    gui_element_set_size(element_id, width, height);
    data = func_00503708(data, 0, 0, id_base, element_id, flags, 1);
    data = func_005033D0(data, id_base, element_id, flags);
    if (!is_root) {
        data = func_00502478(data, 0x1000);
    }
    return data;
}
