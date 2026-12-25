#include "common.h"
#include "names/game.h"
typedef struct {
    u8 pad0[0x124];
    s32 pending[36];
    u8 close_requested[1];
} GuiPageScreens;
s32 gui_page_current_place();
/* Queues screen as the next screen of the place now running, when nothing is queued there and no
   close is requested; returns 1 when queued. */
s32 gui_page_set_next_screen(GuiPageScreens **page, s32 screen) {
    s32 place = gui_page_current_place();
    if (place < 0) return 0;
    if ((*page)->pending[place] == 0 && (*page)->close_requested[place] == 0) {
        (*page)->pending[place] = screen;
        return 1;
    }
    return 0;
}
