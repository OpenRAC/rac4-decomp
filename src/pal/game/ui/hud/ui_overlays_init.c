/* cflags: -G16 -fno-rerun-cse-after-loop */
#include "pal/context_entries.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 D_00221678[3];
extern void fill_words(void *, s32, s32);
extern void ui_overlays_set_default_masks(void);

/* Clear the four contexts and run the initializers before setting the wanted masks. */
void ui_overlays_init(void)
{
    s32 i;

    fill_words(ui_overlay_slots, 0, 0x40);
    fill_words(D_00221678, 0, 0xC);
    for (i = 0; i < 11; i++) {
        if (ui_overlay_handlers[i].init) {
            ui_overlay_handlers[i].init();
        }
    }
    ui_overlays_set_default_masks();
}
