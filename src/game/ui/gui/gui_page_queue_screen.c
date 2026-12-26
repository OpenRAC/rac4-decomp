#include "common.h"
#include "names/game.h"
typedef struct {
    char pad[0xE4];
    s32 screens[16];
    void *pending[16];
} GuiPageScreens;
s32 gui_id_base_get(s32 *arg0);
/* Queues a screen that is not running into the first free place of the page and returns the
   place, or -1. */
s32 gui_page_queue_screen(GuiPageScreens **page, void *screen)
{
    s32 place = -1;
    s32 i;
    if (!gui_id_base_get(screen)) {
        for (i = 0; i < 16; i++) {
            if (!(*page)->screens[i] && !(*page)->pending[i]) {
                (*page)->pending[i] = screen;
                place = i;
                break;
            }
        }
    }
    return place;
}
