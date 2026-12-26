#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

void mp_preview_models_release();
void mp_preview_models_save_state(s32);
void mp_preview_models_load();
extern s32 mp_preview_model_classes;

/* Changes the class of a preview slot and reloads the models. */
void mp_preview_model_set_class(s32 model_class, s32 slot) {
    mp_preview_models_save_state(slot);
    *(s32 *)((slot * 4) + (u8 *)&mp_preview_model_classes) = model_class;
    mp_preview_models_release();
    mp_preview_models_load();
}
