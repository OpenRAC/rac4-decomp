/* cflags: -ffast-math */
#include "pal/object_data.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x34];
    f32 size;
} EntryInfo;

typedef struct {
    u8 pad00[0x3F8];
    s32 list;
} Owner;

typedef struct Vec3Obj Vec3Obj;

extern s32 func_L01_00573B80(Vec3Obj *record, f32 x, f32 y, f32 z);
extern s32 func_L01_00572A68(s32 list, void *record);
extern u8 tactical_paint_shape_short[];

/* Add the entry's position to the owner's list with the configured size capped at 8. */
void squad_add_member_to_map(Owner *owner, PalObject *entry)
{
    const EntryInfo *info = (const EntryInfo *)(u32)func_0047BBD8(entry);

    if (info) {
        f32 size = info->size;
        vu0_q position = entry->position;
        size = size < 8.0f ? size : 8.0f;
        func_L01_00573B80((Vec3Obj *)tactical_paint_shape_short, vec_x(position), vec_y(position), size);
        func_L01_00572A68(owner->list, tactical_paint_shape_short);
    }
}
