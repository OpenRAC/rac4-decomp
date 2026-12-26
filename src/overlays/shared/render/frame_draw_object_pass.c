#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern void moby_textures_upload_pass(void);
extern void mobys_prepare_draw_lists(void);
extern void moby_list_draw_shared_vertices(void);
extern void moby_list_draw(void);
extern void tie_color_cache_allocate(void);
extern void func_L00_006959E8(void);
extern void func_L00_00695A20(void);
extern void flush_cache(s32);
extern void func_L00_005BCCA8(s32, void *, s32);
extern void flagged_tie_classes_restore(s32);
extern void func_L00_00678CD0(void *);
extern void func_L00_00679210(s32, u64, s32);
extern u8 D_004CBBA0;
extern u8 D_100AE0[];
extern u8 D_115B50[];
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern s32 dma_packet_ptr;
extern s32 flagged_tie_restore_pending;
/* Builds one pass of the frame draw list: sets the GS test register, runs the level render steps
   and appends the closing packets. */
void frame_draw_object_pass(void) {
    s32 packet;

    func_L00_00679210(0x47, 0x5340B, 0);
    vram_alloc_ptr = (s32) vram_alloc_base;
    flush_cache(0);
    func_L00_006959E8();
    mobys_prepare_draw_lists();
    moby_textures_upload_pass();
    flush_cache(0);
    tie_color_cache_allocate();
    func_L00_00678CD0(&D_115B50);
    moby_list_draw_shared_vertices();
    moby_list_draw();
    func_L00_00695A20();
    func_L00_00678CD0(&D_100AE0);
    packet = dma_packet_ptr;
    if (flagged_tie_restore_pending != 0) {
        flagged_tie_classes_restore(packet);
        packet = dma_packet_ptr;
    }
    func_L00_005BCCA8(packet, &D_004CBBA0, 0x20);
    dma_packet_ptr += 0x20;
}
