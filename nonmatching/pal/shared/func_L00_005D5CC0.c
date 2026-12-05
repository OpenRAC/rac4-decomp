/* Not matching yet: BYTES 72/196 (23 words differ). Copies and resolves the payload. Address and loop scheduling differ. */
/* Reproduce with python tools/check_func.py --version pal func_L00_005D5CC0 nonmatching/pal/shared/func_L00_005D5CC0.c --diff */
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

extern s32 D_L00_00222614;
extern u32 D_L00_00222618;
extern u32 D_L00_00275540[];

void func_L00_005D5CC0(const SectionHeader *section, u32 *position) {
    u32 size;
    const u8 *data;
    const u32 *offsets;
    s32 i;
    u32 *entry;

    D_L00_00222614 = section->count;
    D_L00_00222618 = *position;
    size = section->size;
    data = (const u8 *)section + section->offset;
    offsets = (const u32 *)(section + 1);
    *position = align64(*position + size);
    if (size != 0) {
        func_00453FE8((void *)D_L00_00222618, data, size);
    }
    for (i = 0; i < D_L00_00222614; i++) {
        entry = (u32 *)(D_L00_00222618 + *offsets++);
        D_L00_00275540[i] = (u32)entry;
        entry[1] = 0;
    }
}
