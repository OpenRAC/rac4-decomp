#include "common.h"
#include "names/core.h"

// Return the float at offset four.
f32 voice_get_histogram_level(void *object) {
    return *(f32 *)((u8 *)object + 4);
}
