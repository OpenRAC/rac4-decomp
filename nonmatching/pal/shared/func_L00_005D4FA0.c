/* Not matching yet: SIZE ours 264 / disc 280. The tag, float fields and reference agree. The loop memory schedule differs. */
/* Reproduce with python tools/check_func.py --version pal func_L00_005D4FA0 nonmatching/pal/shared/func_L00_005D4FA0.c --diff */
#include "common.h"

typedef struct {
    s32 count;
    u32 offset, size, reserved;
} SectionHeader;

extern void func_00453E20(void *, s32, u32);
extern void func_00453F30(void *, const void *, u32);
extern void func_00453FE8(void *, const void *, u32);

static inline u32 align64(u32 position) {
    return (position + 0x3F) & 0xFFFFFFC0u;
}

typedef struct {
    u32 id;
    f32 position[3], extent[3];
    s32 reference;
} InputBounds;

typedef struct {
    f32 position[3];
    u32 id;
    f32 extent[3];
    s32 reference;
} AssetBounds;

extern u32 D_L00_002221D0;
extern s32 D_L00_002221D4;

void func_L00_005D4FA0(const SectionHeader *section, u32 *position) {
    const u32 *input;
    const f32 *xyz;
    AssetBounds *row;
    s32 i;
    u32 size;

    D_L00_002221D4 = section->count;
    size = D_L00_002221D4 * sizeof(AssetBounds);
    D_L00_002221D0 = *position;
    *position += size;
    input = (const u32 *)(section + 1);
    if (D_L00_002221D4 != 0) {
        func_00453E20((void *)D_L00_002221D0, 0, D_L00_002221D4 * sizeof(AssetBounds));
    }
    *position = align64(*position);
    for (i = 0; i < D_L00_002221D4; i++) {
        row = &((AssetBounds *)D_L00_002221D0)[i];
        row->id = *input++;
        xyz = (const f32 *)input;
        row->position[0] = xyz[0];
        row->position[1] = xyz[1];
        row->position[2] = xyz[2];
        input += 3;
        xyz = (const f32 *)input;
        row->extent[0] = xyz[0];
        row->extent[1] = xyz[1];
        row->extent[2] = xyz[2];
        input += 3;
        row->reference = *input++;
    }
}
