#include "common.h"

extern const u8 *func_005034E8(const u8 *stream, u32 limit);
extern u32 func_005034B8(const u8 *stream);
extern u32 func_005034B0(const u8 *stream);
extern f32 func_005034C0(const u8 *stream);
extern s32 func_00507C08(u32 handle);
extern s32 func_005049B8(u32 handle, u32 color);
extern s32 func_00505E00(u32 handle, u32 mask, u32 value);
extern s32 func_00506000(u32 handle, s32 visible);
extern void func_00506C08(s32 type, u32 handle);
extern s32 func_00506E68(s32 parent, u32 child);
extern s32 func_005052D0(u32 handle, f32 x, f32 y);
extern s32 func_00506978(u32 handle, f32 x, f32 y);
extern const u8 *func_005047A0(const u8 *stream, s32 stopAtMarker, u32 root,
                               u32 base, u32 parent, u32 flags, s32 attach);
extern const u8 *func_00504468(const u8 *stream, u32 base, u32 parent, u32 flags);

/* Creates a container element from the layout data with its id, position, size, visibility and
   flags, attaches it to a root slot or a parent, then loads its children and actions; returns
   the next position. */
const u8 *func_00503580(const u8 *data, s32 is_root, u32 id_base, u32 parent, u32 flags, s32 attach)
{
    u32 mask;
    u32 element_id;
    f32 x, y, width, height;
    u32 anim_index;
    s32 visible;
    s32 bit;

    if (flags & 1) {
        data = func_005034E8(data, 0x1000);
        data = func_005034E8(data, 0x1000);
    }
    mask = func_005034B8(data);
    data += 4;
    element_id = func_005034B8(data) + id_base;
    data += 4;
    x = func_005034C0(data);
    data += 4;
    y = func_005034C0(data);
    data += 4;
    width = func_005034C0(data);
    data += 4;
    height = func_005034C0(data);
    data += 4;
    anim_index = func_005034B0(data);
    data += 4;
    visible = func_005034B8(data) != 0;
    data += 4;
    func_00507C08(element_id);
    func_005049B8(element_id, anim_index);
    for (bit = 0; bit < 8; ++bit) {
        u32 flag = 1u << bit;
        func_00505E00(element_id, flag, mask & flag);
    }
    func_00506000(element_id, visible);
    if (attach) {
        if (is_root) {
            func_00506C08(parent, element_id);
        } else {
            func_00506E68(parent, element_id);
        }
    }
    func_005052D0(element_id, x, y);
    func_00506978(element_id, width, height);
    data = func_005047A0(data, 0, 0, id_base, element_id, flags, 1);
    data = func_00504468(data, id_base, element_id, flags);
    if (!is_root) {
        data = func_005034E8(data, 0x1000);
    }
    return data;
}
