/* Not matching yet: SIZE ours 192 / disc 200. Representative of three 0x80-stride loaders. Stack frame and address scheduling differ. */
/* cflags: @ee296 -O2 -G8 -fno-gcse */
/* Reproduce with python tools/check_func.py --version pal func_L00_005D5FB8 nonmatching/pal/shared/func_L00_005D5FB8.c --diff */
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

extern s32 D_L00_002225E4, D_L00_00222608, D_L00_00222610, D_L00_00222600;
extern u32 D_L00_002225E0, D_L00_00222604, D_L00_0022260C, D_L00_002225FC;

static inline void load_records(const SectionHeader *header, u32 *position, s32 *count,
                                u32 *base, u32 stride) {
    s32 i;
    u32 size;
    const u8 *source;

    *count = header->count;
    size = *count * stride;
    *base = *position;
    *position = align64(*position + size);
    source = (const u8 *)(header + 1);
    if (*count != 0) {
        func_00453E20((void *)*base, 0, *count * stride);
    }

    i = 0;
    if (*count > 0) {
        do {
            func_00453F30((void *)(*base + i * stride), source, stride);
            i++;
            source += 0x80;
        } while (i < *count);
    }
}


void func_L00_005D5FB8(const SectionHeader *section, u32 *position) {
    load_records(section, position, &D_L00_002225E4, &D_L00_002225E0, 0x80);
}
