#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void disc_read_wait(s32);
extern s32 disc_read_blocking(s32, void *, u32, s32, s32, s32, s32);
extern void gs_upload_texture_with_clut(void *, u64 *, s32, s32);
extern u64 D_0021DA88;
extern char moby_grid[];
typedef struct DiscToc {
    char pad[0x64C];
    u32 base_sector, image_sector;
    s32 image_sector_count;
} DiscToc;
typedef struct VramLayout {
    char pad[0x14];
    s32 f14;
    char pad18[0x34];
    s32 f4C;
} VramLayout;
extern DiscToc disc_file_table[];
extern VramLayout vram_layout[];

/* Transfer the image and retain the packed result of its descriptor conversion. */
void boot_texture_load(void)
{
    u64 output[3];
    void *buffer = moby_grid;
    disc_read_wait(1);
    disc_read_blocking(0, buffer, disc_file_table[0].image_sector + disc_file_table[0].base_sector,
                  disc_file_table[0].image_sector_count, 0, 0, 0);
    gs_upload_texture_with_clut(buffer, output, vram_layout[0].f4C, vram_layout[0].f14);
    D_0021DA88 = output[0];
}
