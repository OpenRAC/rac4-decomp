#include "common.h"

extern u8 *D_00221E20;
extern s32 D_0021DA30;
extern u8 D_003DA500[];
extern void func_00453718(void *, void *, s32);
extern void func_004E7B88(void);

/* Queues the upload of a texture of the given size and format into the next free VRAM and returns its block address.
   quadwords is read before it is set for any other format, as on the disc. */
s32 func_00449120(s32 src, s32 width_log2, s32 height_log2, s32 psm) {
    s32 buffer_width = width_log2 - 6;
    s32 quadwords;
    s32 vram_addr;
    s32 block;
    u8 *packet;

    vram_addr = 1;
    if (buffer_width < 0) buffer_width = 0;
    func_00453718(D_00221E20, D_003DA500, 0x70);
    buffer_width = vram_addr << buffer_width;
    switch (psm) {
        case 0x14:
            quadwords = (vram_addr << (width_log2 + height_log2)) >> 5;
            break;
        case 0x13:
            quadwords = (vram_addr << (width_log2 + height_log2)) >> 4;
            break;
        case 2:
            quadwords = (vram_addr << (width_log2 + height_log2)) >> 3;
            break;
        case 0:
            quadwords = (vram_addr << (width_log2 + height_log2)) >> 2;
            break;
    }
    vram_addr = D_0021DA30;
    block = vram_addr >> 8;
    D_0021DA30 = vram_addr + (quadwords << 4);
    packet = D_00221E20;
    *(u8 *)(packet + 0x26) = buffer_width;
    *(u8 *)(packet + 0x27) = psm;
    *(s32 *)(packet + 0x64) = src;
    *(s16 *)(packet + 0x24) = block;
    *(s32 *)(packet + 0x30) = 1 << width_log2;
    *(s32 *)(packet + 0x34) = 1 << height_log2;
    *(s32 *)(packet + 0x50) = quadwords | 0x8000;
    *(s32 *)(packet + 0x60) = quadwords | 0x30000000;
    *(s32 *)(packet + 0x6C) = quadwords | 0x50000000;
    D_00221E20 = D_00221E20 + 0x70;
    func_004E7B88();
    return block;
}
