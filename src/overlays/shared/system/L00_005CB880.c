#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 D_001DFD1C[];
extern s32 vram_alloc_base;
extern u8 D_00249350[];
extern u8 D_00249070[];
extern u8 D_0024CD70[];
extern u8 D_0024C5F0[];
extern u8 D_00331B00[];
extern u8 D_00331700[];
extern u8 D_0032A8E0[];
extern u8 D_0032A2E0[];
extern s32 D_0026B7E0[];
extern void func_001637F0(void);
extern void func_004E7520(void);
extern void func_0045F700(void);
extern void fill_words(u8 *, s32, s32);
extern void func_00447A10(void);
extern void func_00447BA8(void);
extern void func_L00_005B2AF0(void);
extern void func_004E7638(void);
extern void func_L00_006088B8(void);
extern void gfx_install_dma_handlers(void);
extern void func_L00_005DEC30(void);
extern void func_L00_005DEDA8(void);
s32 D_gp_v = 0;

/* Resets per-level rendering and system state: clears the class and instance tables,
   reinitializes the display lists and DMA handlers and zeroes 128 words. */
void func_L00_005CB880(void) {
    s32 i;
    s32 v;

    func_001637F0();
    func_004E7520();
    func_0045F700();
    v = D_001DFD1C[0];
    D_gp_v = v;
    vram_alloc_base = v;
    fill_words(D_00249350, -1, 0x2800);
    fill_words(D_00249070, -1, 0x1E0);
    fill_words(D_0024CD70, -1, 0xF00);
    fill_words(D_0024C5F0, 0, 0xF0);
    fill_words(D_00331B00, -1, 0x800);
    fill_words(D_00331700, 0, 0x80);
    fill_words(D_0032A8E0, -1, 0x400);
    fill_words(D_0032A2E0, 0, 0x40);
    func_00447A10();
    func_00447BA8();
    func_L00_005B2AF0();
    func_004E7638();
    func_L00_006088B8();
    gfx_install_dma_handlers();
    func_L00_005DEC30();
    func_L00_005DEDA8();
    for (i = 0x7F; i >= 0; i--) {
        D_0026B7E0[i] = 0;
    }
}
