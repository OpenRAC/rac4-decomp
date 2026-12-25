#include "common.h"
#include "names/level_00.h"

extern s32 mp_preview_model_count;

void func_004645E8();                                  /* extern */
void func_0046D668();                                  /* extern */
void func_004E7830();                                 /* extern */

/* Waits for the packet, deletes the HUD models and pops one extra class per loaded preview. */
void func_L00_00717C68(void) {
    s32 var_s0;

    var_s0 = 0;
    func_004E7830(1);
    func_0046D668();
    if (mp_preview_model_count > 0) {
        do {
            var_s0 += 1;
            func_004645E8();
        } while (var_s0 < mp_preview_model_count);
    }
}
