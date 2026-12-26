#include "common.h"
#include "names/game.h"

typedef struct GuiManager GuiManager;
struct GuiManager {
    char _p0[0x4];
    s32 *pages;
};


/* Puts page `page` into manager slot index (below 8) if the slot is empty; returns 1 when stored. */
s32 gui_manager_set_page(GuiManager *manager, u32 index, s32 page) {
    s32 *temp_v0;

    if (index < 8U) {
        temp_v0 = manager->pages + index;
        if (*temp_v0 == 0) {
            *temp_v0 = page;
            return 1;
        }
    }
    return 0;
}
