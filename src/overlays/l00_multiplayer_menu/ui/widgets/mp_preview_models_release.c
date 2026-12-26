#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_preview_model_count;

void moby_extra_class_pop();                                  /* extern */
void hud_moby_delete_all();                                  /* extern */
void packet_wait_flags();                                 /* extern */

/* Waits for the packet, deletes the HUD models and pops one extra class per loaded preview. */
void mp_preview_models_release(void) {
    s32 var_s0;

    var_s0 = 0;
    packet_wait_flags(1);
    hud_moby_delete_all();
    if (mp_preview_model_count > 0) {
        do {
            var_s0 += 1;
            moby_extra_class_pop();
        } while (var_s0 < mp_preview_model_count);
    }
}
