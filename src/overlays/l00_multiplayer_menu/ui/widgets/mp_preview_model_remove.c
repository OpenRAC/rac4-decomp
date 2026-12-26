#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_preview_model_classes;
extern s32 mp_preview_model_count;
extern void mp_preview_models_release(void);
extern void mp_preview_models_save_state();
extern void mp_preview_models_load();

// Clears a slot and decrements the count.
void mp_preview_model_remove(s32 arg0) {
    mp_preview_models_save_state(arg0);
    mp_preview_models_release();
    *(s32 *)((arg0 * 4) + (u8 *)&mp_preview_model_classes) = -1;
    mp_preview_model_count = mp_preview_model_count - 1;
    mp_preview_models_load(-1);
}
