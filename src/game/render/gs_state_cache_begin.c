/* cflags: */
/* C from the PAL source src/pal/game/render/gs_state_cache_begin.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    u64 f10;
    u64 pad18;
    u64 f20;
    u64 pad28;
    u64 f30;
    u64 pad38;
    u64 f40;
    u64 pad48;
    u64 f50;
    u64 pad58;
    u64 f60;
} GsStatePacket;

typedef struct {
    u8 active;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[4];
    u64 f18;
    u64 f20;
    u64 f28;
    u64 f30;
    u64 f38;
    u64 tex0;
    u64 f48;
} GsStateCache;

typedef struct {
    u8 pad0[0x250];
    s32 r;
    s32 g;
    s32 b;
} S_Col;

extern s32 vram_depth_buffer_address[];
extern u64 gs_default_zbuf_packet_data[];
extern GsStatePacket gs_default_state_packet;
extern u32 *display_list_cursor;
extern S_Col view_render_params;
extern u64 gs_fog_color_packet_data[];
extern u32 D_00221270;
extern u32 ribbon_strip_colors;
extern u32 ribbon_strip_uvs;
extern u32 D_0022127C;

extern void vu1_sprite_program_setup(void);

/* Queues the default GS state, records it in the state cache, sets the fog color, loads the VU1
   program, points the three vertex buffers into the scratchpad and marks the cache active. */
void gs_state_cache_begin(GsStateCache *cache)
{
    s64 v = (vram_depth_buffer_address[0] >> 13) | 0x1000000;

    gs_default_state_packet.f10 = v;
    gs_default_zbuf_packet_data[0] = v;
    display_list_cursor[0] = 0x30000007;
    display_list_cursor[1] = (u32)&gs_default_state_packet;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000007;
    display_list_cursor += 4;
    cache->fC = 3;
    cache->f10 = 0x7C;
    cache->f8 = 1;
    cache->f4 = 0;
    cache->f18 = gs_default_state_packet.f30;
    cache->f20 = gs_default_state_packet.f50;
    cache->f28 = gs_default_state_packet.f60;
    cache->f30 = gs_default_state_packet.f40;
    cache->f38 = gs_default_state_packet.f20;
    cache->tex0 = 0;
    cache->f48 = gs_default_state_packet.f10;
    gs_fog_color_packet_data[0] = (s64)view_render_params.r | ((s64)view_render_params.g << 8) | ((s64)view_render_params.b << 16);
    vu1_sprite_program_setup();
    D_00221270 = 0x70000000;
    ribbon_strip_colors = 0x70001000;
    ribbon_strip_uvs = 0x70001400;
    D_0022127C = 0x70001C00;
    cache->active = 1;
}
