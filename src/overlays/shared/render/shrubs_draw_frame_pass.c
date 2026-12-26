#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern void flush_cache(s32);
extern void func_L00_005BCD40(void *, s32, s32);
extern void shrub_textures_link_upload_chain(void);
extern void shrubs_draw(void);
extern void func_L00_006959E8(void);
extern void func_L00_00695A20(void);
extern s32 D_002222D8;
extern s32 frame_link_packet;
extern s32 dma_packet_ptr;
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern u8 D_0032A4E0[];
/* Starts the frame draw list: resets the texture memory pointer, runs the render steps and
   closes the chain, then sets D_002222D8 to 6. */
void shrubs_draw_frame_pass(void) {
    s32 packet = dma_packet_ptr;
    frame_link_packet = packet;
    vram_alloc_ptr = vram_alloc_base;
    packet += 0x10;
    dma_packet_ptr = packet;
    flush_cache(0);
    func_L00_006959E8();
    shrubs_draw();
    func_L00_00695A20();
    func_L00_005BCD40(&D_0032A4E0, 0x3200, 0x40);
    shrub_textures_link_upload_chain();
    D_002222D8 = 6;
}
