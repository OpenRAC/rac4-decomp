#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct TexInfo {
    s32 z;
    u8 pad4[0x10];
    s16 *index;
    u8 *entries;
} TexInfo;

extern u8 *dma_packet_ptr;
extern TexInfo screen_texture_table;
extern s32 screen_info[];

u64 hud_texture_get_tex0(s32);

/* Draws a texture from the table as a screen rectangle at the given position and size with the
   given alpha. */
void screen_texture_draw(s32 texture_id, s32 x, s32 y, s32 w, s32 h, s32 alpha) {
    u8 *texture;
    u8 *packet;
    s32 texture_width;
    s32 texture_height;

    texture = screen_texture_table.entries + screen_texture_table.index[texture_id * 2 + 1] * 8;
    texture_width = 1 << texture[6];
    texture_height = 1 << texture[7];
    *(u32 *)(dma_packet_ptr + 0) = 0x10000005;
    *(u32 *)(dma_packet_ptr + 4) = 0;
    *(u32 *)(dma_packet_ptr + 8) = 0;
    *(u32 *)(dma_packet_ptr + 12) = 0x50000005;
    packet = dma_packet_ptr + 16;
    dma_packet_ptr = packet;
    *(u64 *)(packet + 0x0) = 0x7400000000008001;
    *(u64 *)(packet + 0x8) = 0x5353106;
    *(u64 *)(packet + 0x10) = hud_texture_get_tex0(texture_id);
    *(u64 *)(packet + 0x18) = 0x156;
    *(u64 *)(packet + 0x20) = ((s64)alpha << 24) | 0x7F7F7F;
    *(u64 *)(packet + 0x28) = 0;
    *(u64 *)(packet + 0x30) = (x * 16 + screen_info[4] - 8) | ((s64)(y * 16 + screen_info[5] - 8) << 16) | ((s64)screen_texture_table.z << 32);
    *(u64 *)(packet + 0x38) = (texture_height << 20) + (texture_width << 4);
    *(u64 *)(packet + 0x40) = ((x + w) * 16 + screen_info[4] - 8) | ((s64)((y + h) * 16 + screen_info[5] - 8) << 16) | ((s64)screen_texture_table.z << 32);
    *(u64 *)(packet + 0x48) = 0;
    dma_packet_ptr += 0x50;
}
