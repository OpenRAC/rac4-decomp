#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

/* The entry path saves a word; the exit path restores its low halfword. */
typedef union SavedValue {
    s32 word;
    u16 half;
} SavedValue;

typedef struct Environment {
    u32 unknown0[3];
    u32 begin;
    u32 end;
} Environment;

typedef struct State {
    u32 begin;
    u32 end;
    u32 limit;
    u32 unknownC[2];
    u32 scratch;
    u32 value;
} State;

extern Environment memory_layout;
extern State credits_state;
extern u32 frame_counter;
extern u32 packet_buffer_size;
extern u32 D_0021EE68;
extern u32 vram_alloc_base;
extern s16 D_00206A18[];
extern f32 D_002212D0;
SavedValue D_0021EBAC = {-1};
extern void packet_wait_flags(u32 mask);
extern s32 sce_gs_sync_v(s32 mode);
extern void dma_buffer_reset(void);
extern void audio_stop_all(s32 mode);

void credits_begin(void)
{
    packet_wait_flags(1);
    sce_gs_sync_v(0);
    ++frame_counter;
    credits_state.scratch = packet_buffer_size - 0x60000U;
    credits_state.begin = memory_layout.begin + 0x60000U;
    credits_state.end = memory_layout.end + 0x60000U;
    credits_state.limit = credits_state.begin + 0xD0800U;
    D_0021EE68 = 0x2000;
    packet_buffer_size = 0x60000;
    dma_buffer_reset();
    audio_stop_all(1);
    credits_state.value = vram_alloc_base;
    D_002212D0 = 1.0f;
    D_0021EBAC.word = D_00206A18[0];
}

extern u32 credits_saved_vram_base[];
extern void packet_buffer_set_level_size(void);
extern void screen_fade_to_black(s32 count, s32 flag);

void credits_end(void)
{
    packet_wait_flags(1);
    packet_buffer_set_level_size();
    dma_buffer_reset();
    D_002212D0 = 0.0f;
    vram_alloc_base = credits_saved_vram_base[0];
    screen_fade_to_black(30, 0);
    D_00206A18[0] = D_0021EBAC.half;
}
