#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u128 gs_textured_quad_giftag[];
extern int dma_packet_ptr;
extern char quad_draw_context_full;

extern void func_L00_005B5D90(void *, s32, s64);

/* Writes a four-vertex textured strip to the display list from arrays of positions, colors and
   texture coordinates, with the given texture register; the clamp flag selects the first
   register value. */
void gs_textured_quad_draw(u64 *positions, s32 *colors, s32 *texcoords, s64 texture, s32 clamp) {
    s64 *packet;

    ((s32 *)dma_packet_ptr)[0] = 0x10000009;
    ((s32 *)dma_packet_ptr)[1] = 0;
    ((s32 *)dma_packet_ptr)[2] = 0;
    ((s32 *)dma_packet_ptr)[3] = 0x50000009;
    dma_packet_ptr += 0x10;
    *(u128 *)dma_packet_ptr = gs_textured_quad_giftag[0];
    dma_packet_ptr += 0x10;
    packet = (s64 *)dma_packet_ptr;
    if (clamp) {
        packet[0] = 5;
    } else {
        packet[0] = 0;
    }
    packet[1] = texture;
    packet[2] = 0x154;
    packet[3] = texcoords[0];
    packet[4] = colors[0];
    packet[5] = positions[0];
    packet[6] = texcoords[1];
    packet[7] = colors[1];
    packet[8] = positions[1];
    packet[9] = texcoords[2];
    packet[10] = colors[2];
    packet[11] = positions[2];
    packet[12] = texcoords[3];
    packet[13] = colors[3];
    packet[14] = positions[3];
    packet[15] = 0;
    dma_packet_ptr += 0x80;
    func_L00_005B5D90(&quad_draw_context_full, 6, texture);
}
