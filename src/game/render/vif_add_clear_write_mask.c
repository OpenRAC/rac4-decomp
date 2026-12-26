#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 *display_list_cursor;
/* Writes the command fields and advances the buffer by four words. */
void vif_add_clear_write_mask(void)
{
    display_list_cursor[0] = 0x10000000;
    display_list_cursor[2] = 0x20000000;
    display_list_cursor[3] = 0;
    display_list_cursor += 4;
}
