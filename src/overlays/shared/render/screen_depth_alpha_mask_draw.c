#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 screen_effect_width, screen_effect_height;
extern s32 dma_packet_ptr;
s32 depth_mask_distance = 0;
extern void depth_buffer_invert_packet(u64 **, s32, s32, s32, s32, s32, s32, s32);
extern void depth_tested_alpha_sprite_packet(u64 **, s32, s32, s32, s32, s32, s32, s32, s32);

/* Builds three display packets over the whole screen: inverts the depth buffer, writes the
   frame's alpha where a sprite at depth 0xFFFFFF - `depth_mask_distance` passes the depth test, and inverts
   the depth buffer back. */
void screen_depth_alpha_mask_draw(void)
{
  u64 *packet;
  int quadword_size;
  s32 start;
  u32 quadwords;
  u32 bytes;
  start = dma_packet_ptr + 0x10;
  packet = (u64 *) start;
  depth_buffer_invert_packet(&packet, screen_effect_width, screen_effect_height, screen_effect_width >> 6, 0, 0, (screen_effect_width + 1) << 4, (screen_effect_height + 1) << 4);
  quadwords = (((u32) packet) - ((u32) start)) >> 4;
  ((s32 *) dma_packet_ptr)[0] = quadwords | 0x10000000;
  ((s32 *) dma_packet_ptr)[1] = 0;
  ((s32 *) dma_packet_ptr)[2] = 0;
  ((s32 *) dma_packet_ptr)[3] = quadwords | 0x50000000;
  quadword_size = 16;
  dma_packet_ptr += (quadwords * 16) + quadword_size;
  start = dma_packet_ptr + 0x10;
  packet = (u64 *) start;
  depth_tested_alpha_sprite_packet(&packet, screen_effect_width, screen_effect_height, screen_effect_width >> 6, 0, 0, (screen_effect_width + 1) << 4, (screen_effect_height + 1) << 4, 0xFFFFFF - depth_mask_distance);
  bytes = ((u32) packet) - ((u32) start);
  quadwords = bytes >> 4;
  ((s32 *) dma_packet_ptr)[0] = quadwords | 0x10000000;
  ((s32 *) dma_packet_ptr)[1] = 0;
  ((s32 *) dma_packet_ptr)[2] = 0;
  ((s32 *) dma_packet_ptr)[3] = quadwords | 0x50000000;
  dma_packet_ptr += (quadwords * quadword_size) + quadword_size;
  start = dma_packet_ptr + 0x10;
  packet = (u64 *) start;
  depth_buffer_invert_packet(&packet, screen_effect_width, screen_effect_height, screen_effect_width >> 6, 0, 0, (screen_effect_width + 1) << 4, (screen_effect_height + 1) << 4);
  bytes = ((u32) packet) - ((u32) start);
  quadwords = bytes >> 4;
  ((s32 *) dma_packet_ptr)[0] = quadwords | 0x10000000;
  ((s32 *) dma_packet_ptr)[1] = 0;
  ((s32 *) dma_packet_ptr)[2] = 0;
  ((s32 *) dma_packet_ptr)[3] = quadwords | 0x50000000;
  dma_packet_ptr += (quadwords * quadword_size) + quadword_size;
}
