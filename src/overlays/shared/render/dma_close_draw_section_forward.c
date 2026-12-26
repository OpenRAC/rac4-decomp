#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void dma_close_draw_section();                                  /* extern */

/* Calls dma_close_draw_section. */
void dma_close_draw_section_forward(void) {
    dma_close_draw_section();
}
