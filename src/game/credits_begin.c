#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad0C;
    s32 pad10;
    s32 f14;
    s32 f18;
} S_4454E0;

extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void dma_buffer_reset(void);
extern void audio_stop_all(s32);
extern S_4454E0 credits_state;
extern s32 memory_layout[];
extern s32 frame_counter;
extern f32 D_002211D0;
extern s32 packet_buffer_size;
extern s32 D_0021EDE8;
extern s32 vram_alloc_base;

/* from rac2-decomp's func_00278EB0 */
void credits_begin(void) {
    S_4454E0 *state;

    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_counter++;
    state = &credits_state;
    state->f14 = packet_buffer_size - 0x60000;
    state->x = memory_layout[3] + 0x60000;
    state->y = memory_layout[4] + 0x60000;
    state->z = state->x + 0xD0800;
    D_0021EDE8 = 0x2000;
    packet_buffer_size = 0x60000;
    dma_buffer_reset();
    audio_stop_all(1);
    state->f18 = vram_alloc_base;
    D_002211D0 = 1.0f;
}
