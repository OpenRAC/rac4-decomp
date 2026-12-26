/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"

extern vu0_q mp_preview_model_positions[];
extern s32 mp_preview_model_classes[2];
extern s32 mp_preview_color_indices[2];
extern s32 mp_preview_model_count;
extern void mp_preview_models_save_state(s32);
extern void mp_preview_models_release(void);
extern void mp_preview_models_load(void);

static __inline__ vu0_q vec(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Saves the other slots' state, rebuilds the list and stores a class, value and position in the
   slot. */
void mp_preview_model_set(s32 slot, s32 model_class, s32 value, f32 y, f32 z, f32 x) {
    s32 *pk;

    mp_preview_models_save_state(slot);
    mp_preview_models_release();
    mp_preview_model_count++;
    pk = &mp_preview_model_classes[slot];
    mp_preview_model_positions[slot] = vec(x, y, z);
    *pk = model_class;
    mp_preview_color_indices[slot] = value;
    mp_preview_models_load();
}
