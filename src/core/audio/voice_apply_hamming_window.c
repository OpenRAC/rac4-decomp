/* cflags: @divpad */
#include "common.h"
#include "names/core.h"

extern void voice_cosine_window(f32, f32);

/* Divides 2.0 by the integer n and passes the two weighted shares of the quotient on. */
void voice_apply_hamming_window(s32 unused, s32 n) {
    f32 t;

    t = 2.0f / (f32) n;
    voice_cosine_window(t * 0.54f, t * 0.46f);
}
