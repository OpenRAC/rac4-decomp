/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_strength_levels[];
extern f32 voice_level_at(void *, s32, s32);

/* Decodes a 4-bit strength code: writes the table level to second_out, and to first_out either previous or the
   same level when bit 3 is set. */
void voice_decode_strength(s32 code, f32 *first_out, f32 *second_out, f32 previous) {
    s32 flag = code & 8;
    f32 level = voice_level_at(voice_strength_levels, 8, code - flag);

    *second_out = level;
    if (flag == 0) {
        *first_out = previous;
    } else {
        *first_out = level;
    }
}
