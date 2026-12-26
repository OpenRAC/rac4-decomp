#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 libc_sprintf(s32, void *, s32);
extern s32 mp_number_format_view[];
#define D_002218F0 (D_002218F0_[0])

/* Formats value into the buffer out with the format string `mp_number_format`. */
void mp_ladder_format_number(s32 value, s32 out) {
    libc_sprintf(out, &mp_number_format, value);
}
