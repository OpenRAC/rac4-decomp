#include "common.h"
#include "names/levels.h"

extern s32 moby_set_far_drawing(void *, f32, f32, f32);

typedef struct {
    u8 pad0[0x20];
    u8 state;
} Moby;

/* Set the object's flag byte at offset 0x20, then spawn a shadow with fixed coordinates. */
void shadow_only_prop_class_26d0_update(Moby *arg0) {
    if (arg0->state == 0) {
        arg0->state = 1;
    }
    moby_set_far_drawing(arg0, 32.0f, -1.0f, 0.0f);
}
