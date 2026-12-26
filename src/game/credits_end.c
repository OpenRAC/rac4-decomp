#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void packet_wait_flags(s32);
extern void packet_buffer_set_level_size(void);
extern void dma_buffer_reset(void);
extern void screen_fade_to_black(s32, s32);
extern s32 D_002211D0;
extern s32 vram_alloc_base;
extern s32 credits_saved_vram_base[];

/* Calls `packet_wait_flags`(1), `packet_buffer_set_level_size` and `dma_buffer_reset`, clears D_002211D0, copies `credits_saved_vram_base` to `vram_alloc_base` and calls `screen_fade_to_black`(30, 0). */
void credits_end(void) {
    packet_wait_flags(1);
    packet_buffer_set_level_size();
    dma_buffer_reset();
    D_002211D0 = 0;
    vram_alloc_base = credits_saved_vram_base[0];
    screen_fade_to_black(0x1E, 0);
}
