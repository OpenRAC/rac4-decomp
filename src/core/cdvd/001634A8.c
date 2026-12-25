#include "common.h"
#include "names/core.h"

void func_001634F0(f32);
s32 disc_read_is_busy(void);

// Run func_001634F0(0.0f) once, then again while repeat is nonzero and
// `disc_read_is_busy` returns nonzero.
void func_001634A8(s32 repeat) {
    do {
        func_001634F0(0.0f);
    } while (repeat != 0 && disc_read_is_busy() != 0);
}
