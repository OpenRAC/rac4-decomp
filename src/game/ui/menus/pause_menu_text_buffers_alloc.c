#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void pause_menu_text_buffers_clear(s32 *arg0, s32 arg1);
extern u8 pause_menu[];

/* Copy the word at `pause_menu` + 8 into the three words after it, advancing it by 0x800 each time, then call `pause_menu_text_buffers_clear`. */
void pause_menu_text_buffers_alloc(void) {
    u8 *base = pause_menu;
    s32 n = 3;
    s32 *p = (s32 *)(base + 0xC);

    do {
        n--;
        *p = *(s32 *)(base + 8);
        p++;
        *(s32 *)(base + 8) = *(s32 *)(base + 8) + 0x800;
    } while (n >= 0);
    pause_menu_text_buffers_clear(p, n);
}
