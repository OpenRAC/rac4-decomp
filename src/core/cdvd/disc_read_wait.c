#include "common.h"
#include "names/core.h"

void disc_read_update(f32);
s32 disc_read_is_busy(void);

// Run `disc_read_update`(0.0f) once, then again while repeat is nonzero and
// `disc_read_is_busy` returns nonzero.
void disc_read_wait(s32 repeat) {
    do {
        disc_read_update(0.0f);
    } while (repeat != 0 && disc_read_is_busy() != 0);
}
