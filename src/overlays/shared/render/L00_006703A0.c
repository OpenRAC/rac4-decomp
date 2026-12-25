#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"
extern void func_L00_006702B0(void);
extern void func_L00_006707F0(void);
extern void func_L00_00671770(void);
extern void func_L00_00672B48(void);
extern void func_L00_00673898(void);
extern void func_L00_006959E8(void);
extern void func_L00_00695A20(void);
extern void func_00126E20(s32);
extern void func_L00_005BCCA8(s32, void *, s32);
extern void func_L00_00670778(s32);
extern void func_L00_00678CD0(void *);
extern void func_L00_00679210(s32, u64, s32);
extern u8 D_004CBBA0;
extern u8 D_100AE0[];
extern u8 D_115B50[];
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern s32 dma_packet_ptr;
extern s32 D_00222EBC;
/* Builds one pass of the frame draw list: sets the GS test register, runs the level render steps
   and appends the closing packets. */
void func_L00_006703A0(void) {
    s32 packet;

    func_L00_00679210(0x47, 0x5340B, 0);
    vram_alloc_ptr = (s32) vram_alloc_base;
    func_00126E20(0);
    func_L00_006959E8();
    func_L00_006707F0();
    func_L00_006702B0();
    func_00126E20(0);
    func_L00_00673898();
    func_L00_00678CD0(&D_115B50);
    func_L00_00671770();
    func_L00_00672B48();
    func_L00_00695A20();
    func_L00_00678CD0(&D_100AE0);
    packet = dma_packet_ptr;
    if (D_00222EBC != 0) {
        func_L00_00670778(packet);
        packet = dma_packet_ptr;
    }
    func_L00_005BCCA8(packet, &D_004CBBA0, 0x20);
    dma_packet_ptr += 0x20;
}
