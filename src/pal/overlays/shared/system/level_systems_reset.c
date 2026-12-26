#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 level_vram_start_address[];
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;
extern s32 D_0026B8E0[];
extern u8 class_slot_by_id[];
extern u8 moby_class_slot_ids[];
extern u8 D_0024CE70[];
extern u8 D_0024C6F0[];
extern u8 tie_class_texture_indices[];
extern u8 D_00331700[];
extern u8 shrub_class_texture_indices[];
extern u8 D_0032A2E0[];
extern void disc_read_reset(void);
extern void func_L00_0067C410(void);
extern void func_L00_005CCCA8(void);
extern void func_L00_005BDCB8(void *, s32, s32);
extern void func_L00_005AD610(void);
extern void func_L00_005AD7A8(void);
extern void depth_probes_clear(void);
extern void func_L00_0067C528(void);
extern void particle_types_init(void);
extern void gfx_install_dma_handlers(void);
extern void moby_groups_reset(void);
extern void moby_class_pools_reset(void);

// level init
void level_systems_reset(void) {
    s32 i;

    disc_read_reset();
    func_L00_0067C410();
    func_L00_005CCCA8();
    vram_alloc_ptr = level_vram_start_address[0];
    vram_alloc_base = level_vram_start_address[0];
    func_L00_005BDCB8(class_slot_by_id, -1, 0x2800);
    func_L00_005BDCB8(moby_class_slot_ids, -1, 0x1E0);
    func_L00_005BDCB8(D_0024CE70, -1, 0xF00);
    func_L00_005BDCB8(D_0024C6F0, 0, 0xF0);
    func_L00_005BDCB8(tie_class_texture_indices, -1, 0x800);
    func_L00_005BDCB8(D_00331700, 0, 0x80);
    func_L00_005BDCB8(shrub_class_texture_indices, -1, 0x400);
    func_L00_005BDCB8(D_0032A2E0, 0, 0x40);
    func_L00_005AD610();
    func_L00_005AD7A8();
    depth_probes_clear();
    func_L00_0067C528();
    particle_types_init();
    gfx_install_dma_handlers();
    moby_groups_reset();
    moby_class_pools_reset();
    for (i = 0x7F; i >= 0; i--) {
        D_0026B8E0[i] = 0;
    }
}
