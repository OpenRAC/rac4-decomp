#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

void cutscene_skip_prompt_draw(void);
void func_00449840(void);
extern s32 *display_list_cursor;
extern s32 active_display_settings;
extern s32 frame_blit_setup_packet[];
extern s32 level_load_state[];
extern s32 popup_queue[];

/* Builds a DMA chain at `packet`: two referenced data blocks, then what one of two drawing
   routines adds, then an end tag; the chain cursor is left after it. */
void dma_build_setup_chain(s32 *packet)
{
    display_list_cursor = packet;
    packet[0] = 0x30000009;
    display_list_cursor[1] = (active_display_settings + 0xC0) & 0x0FFFFFFF;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000009;
    display_list_cursor[4] = 0x30000025;
    display_list_cursor[5] = (s32)frame_blit_setup_packet;
    display_list_cursor[6] = 0;
    display_list_cursor[7] = 0x50000025;
    display_list_cursor += 8;
    level_load_state[29]++;
    if (popup_queue[0] != 0) {
        cutscene_skip_prompt_draw();
    } else {
        func_00449840();
    }
    display_list_cursor[0] = 0x70000000;
    display_list_cursor[1] = 0;
    display_list_cursor += 4;
}
