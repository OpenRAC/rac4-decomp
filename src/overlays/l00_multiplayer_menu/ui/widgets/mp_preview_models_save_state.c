/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x44];
    f32 unk44;
} PreviewModel;
extern s32 mp_preview_model_random_frames[];
extern PreviewModel *func_L00_005DF120(s32);

/* Keeps the float at +0x44 of each other slot's model, and zeroes the changed slot's. */
void mp_preview_models_save_state(s32 changed_slot) {
    s32 i;
    PreviewModel *m;
    for (i = 0; i < 4; i++) {
        if (i != changed_slot) {
            m = func_L00_005DF120(i);
            if (m != 0) {
                mp_preview_model_random_frames[i] = m->unk44;
            }
        } else {
            mp_preview_model_random_frames[i] = 0;
        }
    }
}
