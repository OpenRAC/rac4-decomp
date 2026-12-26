/* C adapted from rac3-decomp func_003AA028 (NTSC-U func_003A9EE0, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u32 a, b, c, d; } DmaTag;
extern DmaTag *display_list_cursor;
/* Appends a DMA tag with the interrupt bit set, adding x to the tag word. */
void dma_add_irq_tag(u32 x) {
    DmaTag *tag = display_list_cursor++;
    tag->a = x + 0x90000000;
    tag->b = 0; tag->c = 0; tag->d = 0;
}
