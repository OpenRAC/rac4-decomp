#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u32 size;
    u8 reserved[12];
} SectionHeader;

extern void copy_aligned(void *, const void *, u32);

static inline u32 align64(u32 position) {
    return (position + 0x3F) & 0xFFFFFFC0u;
}

extern u32 camera_volume_grid;

/* Copy the section to the current destination and align the next position. */
void level_camera_volume_grid_load(const SectionHeader *section, u32 *position) {
    u32 length;
    const u8 *source = (const u8 *)(section + 1);

    camera_volume_grid = *position;
    length = section->size + 0x4000;
    *position += length;
    copy_aligned((void *)camera_volume_grid, source, length);
    *position = align64(*position);
}

extern u32 D_L00_002400A0[];
extern u32 particle_pool_l00;
extern s32 D_L00_00222660, D_L00_0022265C;
extern s32 D_L00_00222664;
extern u8 D_L00_00275FC0[];
extern void mem_clear_quadword_pairs(void *, s32);

/* Reserve the asset pool and reset its index table. */
void particle_pool_reserve(u32 *position) {
    D_L00_002400A0[0] = *position;
    particle_pool_l00 = *position;
    *position += 0x20000;
    D_L00_00222660 = -1;
    D_L00_0022265C = 0;
    D_L00_00222664 = 0;
    mem_clear_quadword_pairs(D_L00_00275FC0, 0x200);
}
