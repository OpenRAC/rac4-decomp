/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_strlen(s32);
s32 func_L00_005BDC90(s32, s32, f32);

/* Returns whether the whole string drawn at the given scale is wider than the limit. */
s32 text_exceeds_width(s32 text, s32 limit, f32 scale) {
    return limit < func_L00_005BDC90(text, libc_strlen(text), scale);
}
