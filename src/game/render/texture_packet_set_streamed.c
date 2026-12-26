/* cflags: */
/* C from the PAL source src/pal/game/render/texture_packet_set_streamed.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u64 a;
    u64 b;
    u64 c;
} Ent;

extern u64 streamed_texture_regs[];
extern Ent texture_state_packets[];
extern Ent D_00241CF8[];
extern s32 streamed_texture_vram_address[];

/* Writes the GS register values of one texture into a packet from the stored TEX0 and mipmap
   words of the streamed texture list. Index -1 selects the image at a fixed buffer, -2 and -3
   two fixed register sets. */
void texture_packet_set_streamed(u64 *packet, s32 lod_k, s32 min_filter, s32 wrap_s, s32 wrap_t, s32 texture_index) {
    Ent *e;
    u64 a = ((Ent *)streamed_texture_regs)[texture_index].a;
    u64 b = streamed_texture_regs[texture_index * 3 + 1];
    u64 c = streamed_texture_regs[texture_index * 3 + 2];

    if (texture_index >= 0) {
        packet[0] = (b & 0x1C) | 0x20 | ((u64)min_filter << 6) | ((u64)lod_k << 32);
        packet += 2;
        packet[0] = wrap_s | ((u64)wrap_t << 2) | ((u64)texture_index << 24);
        packet += 2;
        packet[0] = a;
        packet[2] = c;
    } else if (texture_index < -1) {
        e = texture_state_packets;
        if (texture_index == -3) {
            e = D_00241CF8;
        }
        packet[0] = ((u64)min_filter << 6) | 0x20 | ((u64)lod_k << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = e->a;
        packet[2] = e->c;
    } else {
        packet[0] = ((u64)min_filter << 6) | 0x20 | ((u64)lod_k << 32);
        packet += 2;
        packet[0] = 5;
        packet += 2;
        packet[0] = (u64)((streamed_texture_vram_address[0] >> 8) | 0x0C004000) | 0x80000004C0000000ULL;
        packet[2] = 0;
    }
}
