#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"
extern void func_00126E20(s32);
extern void func_L00_005BCD40(void *, s32, s32);
extern void func_L00_00666CE8(void);
extern void func_L00_00666FD0(void);
extern void func_L00_006959E8(void);
extern void func_L00_00695A20(void);
extern s32 D_002222D8;
extern s32 D_00222D68;
extern s32 dma_packet_ptr;
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern u8 D_0032A4E0[];
/* Starts the frame draw list: resets the texture memory pointer, runs the render steps and
   closes the chain, then sets D_002222D8 to 6. */
void func_L00_00666EF8(void) {
    s32 packet = dma_packet_ptr;
    D_00222D68 = packet;
    vram_alloc_ptr = vram_alloc_base;
    packet += 0x10;
    dma_packet_ptr = packet;
    func_00126E20(0);
    func_L00_006959E8();
    func_L00_00666FD0();
    func_L00_00695A20();
    func_L00_005BCD40(&D_0032A4E0, 0x3200, 0x40);
    func_L00_00666CE8();
    D_002222D8 = 6;
}
