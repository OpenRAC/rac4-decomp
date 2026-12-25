#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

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
} S_Regs;

typedef struct {
    u8 f0;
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
    u64 f40;
    u64 f48;
} S_Ctx;

typedef struct {
    u8 pad0[0x250];
    s32 r;
    s32 g;
    s32 b;
} S_Col;

extern s32 D_001DFD78[];
extern u64 D_003D7780[];
extern S_Regs gs_default_state_packet;
extern u32 *display_list_cursor;
extern S_Col view_render_params;
extern u64 D_003D7B10[];
extern u32 D_00221370;
extern u32 D_00221374;
extern u32 D_00221378;
extern u32 D_0022137C;

extern void func_0044B3D0(void);

/* Queues the default GS state, records it in the state cache, sets the fog color, loads the VU1
   program, points the three vertex buffers into the scratchpad and marks the cache active. */
void gs_state_cache_begin(S_Ctx *cache)
{
    s64 v = (D_001DFD78[0] >> 13) | 0x1000000;

    gs_default_state_packet.f10 = v;
    D_003D7780[0] = v;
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
    cache->f40 = 0;
    cache->f48 = gs_default_state_packet.f10;
    D_003D7B10[0] = (s64)view_render_params.r | ((s64)view_render_params.g << 8) | ((s64)view_render_params.b << 16);
    func_0044B3D0();
    D_00221370 = 0x70000000;
    D_00221374 = 0x70001000;
    D_00221378 = 0x70001400;
    D_0022137C = 0x70001C00;
    cache->f0 = 1;
}
