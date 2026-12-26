/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 dma_close_draw_section();

/* Closes the draw section of the DMA list with `dma_close_draw_section`. */
void gui_draw_close_section(void) {
    dma_close_draw_section();
}
