#include "common.h"
#include "names/game.h"

typedef struct GuiPage {
    char pad[0xE4];
    void *fE4[16];
    void *f124[16];
    void *f164[16];
    u8 f1A4[16];
    u8 f1B4[16];
} GuiPage;
extern void gui_id_base_reset(void *);

/* Clear all sixteen descriptors and their associated slot state. */
void gui_page_clear_screens(GuiPage **holder)
{
    s32 i = 0;
    do {
        void *p = (*holder)->fE4[i];
        if (p)
            gui_id_base_reset(p);
        (*holder)->fE4[i] = 0;
        (*holder)->f124[i] = 0;
        (*holder)->f164[i] = 0;
        (*holder)->f1B4[i] = 0;
        (*holder)->f1A4[i] = 0;
        i++;
    } while (i < 16);
}
