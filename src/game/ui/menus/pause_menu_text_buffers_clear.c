/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/levels/shared/L01_0047DBB0.c func_L01_0047DE68.
 * Independently reconstructed from RAC4 PAL retail. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 prefix[3];
    void *buffers[4];
} BufferGroup;
extern BufferGroup pause_menu;
extern void fill_words(void *, s32, s32);
/* Zeroes the four 0x800-byte pause menu text buffers. */
void pause_menu_text_buffers_clear(void)
{
    s32 i;
    for (i = 0; i < 4; i++)
        fill_words(pause_menu.buffers[i], 0, 2048);
}
