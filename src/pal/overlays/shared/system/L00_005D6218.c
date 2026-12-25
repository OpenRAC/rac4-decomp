#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u32 size;
    u8 reserved[12];
} SectionHeader;

extern void copy_aligned(void *, const void *, u32);

static inline u32 align64(u32 position) {
    return (position + 0x3F) & 0xFFFFFFC0u;
}

extern u32 D_L00_00222240;

/* Copy the section to the current destination and align the next position. */
void func_L00_005D6218(const SectionHeader *section, u32 *position) {
    u32 length;
    const u8 *source = (const u8 *)(section + 1);

    D_L00_00222240 = *position;
    length = section->size + 0x4000;
    *position += length;
    copy_aligned((void *)D_L00_00222240, source, length);
    *position = align64(*position);
}

extern u32 D_L00_002400A0[];
extern u32 D_L00_00222658;
extern s32 D_L00_00222660, D_L00_0022265C;
extern s32 D_L00_00222664;
extern u8 D_L00_00275FC0[];
extern void func_00453E48(void *, s32);

/* Reserve the asset pool and reset its index table. */
void func_L00_005D6280(u32 *position) {
    D_L00_002400A0[0] = *position;
    D_L00_00222658 = *position;
    *position += 0x20000;
    D_L00_00222660 = -1;
    D_L00_0022265C = 0;
    D_L00_00222664 = 0;
    func_00453E48(D_L00_00275FC0, 0x200);
}
