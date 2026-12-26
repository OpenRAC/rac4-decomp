#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 tie_class_count;
extern u8 *tie_classes[];

/* For each tie class, overwrites the three floats at +0x10 when its byte at +0xE or +0xD is set,
   with values that are probably draw distances. */
void tie_classes_override_draw_distances(void) {
    s32 i;

    for (i = 0; i < tie_class_count; i++) {
        if (tie_classes[i][0xE] != 0) {
            *(f32 *)(tie_classes[i] + 0x10) = -1000.0f;
            *(f32 *)(tie_classes[i] + 0x14) = -1000.0f;
            *(f32 *)(tie_classes[i] + 0x18) = -1000.0f;
        } else if (tie_classes[i][0xD] != 0) {
            *(f32 *)(tie_classes[i] + 0x10) = -1000.0f;
            *(f32 *)(tie_classes[i] + 0x14) = -1000.0f;
            *(f32 *)(tie_classes[i] + 0x18) = 1000000.0f;
        }
    }
}
