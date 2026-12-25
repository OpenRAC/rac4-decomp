/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct Type2 {
    u8 pad0[0x18];
    f32 f18;
    s32 f1C;
    s16 f20;
    u8 pad22[2];
    f32 f24;
    s16 f28;
    u8 pad2A[6];
    f32 f30;
    f32 f34;
} Type2;

typedef struct Type1 {
    void *f0;
    s32 *f4;
    s32 f8;
    u8 padC[4];
    s32 *f10;
    void *f14;
    s32 *f18;
    s32 f1C;
    s32 f20;
    u8 pad24[4];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    f32 f34;
    s32 f38;
    f32 f3C;
    s32 f40;
    s32 f44;
    Type2 *f48;
    s32 f4C;
    u8 pad50[8];
} Type1;

extern s32 *(*voice_alloc[])(s32, s32);

s32 voice_create_sample_ring(s32 arg0, void **arg1);
s32 func_0014B890(s32 **arg0, f32 arg1);
s32 func_00149168(s32 **arg0);
s32 voice_create_pitch_history(void **arg0);
s32 func_00148D10(s32 **arg0);

/* Allocates the encoder analysis state and its sub-objects and sets the defaults; returns 1 on
   failure. */
s32 voice_create_analysis(Type1 **out, s32 context) {
    Type1 *state;
    Type2 *post;

    if (out == NULL) {
        return 1;
    }
    *out = NULL;
    state = (Type1 *)voice_alloc[0](1, 0x58);
    if (state == NULL) {
        return 1;
    }
    *out = state;
    state->f40 = context;
    state->f44 = 1;
    post = (Type2 *)voice_alloc[0](1, 0x38);
    state->f48 = post;
    if (post == NULL) {
        return 1;
    }
    post->f18 = 1.0f;
    post->f1C = 0;
    post->f20 = 0;
    post->f24 = 1.0f;
    post->f28 = 0;
    post->f30 = 1.0f;
    post->f34 = 1.0f;
    if (voice_create_sample_ring(0x173, &state->f0) != 0) {
        return 1;
    }
    if (func_0014B890(&state->f4, 0.99f) != 0) {
        return 1;
    }
    state->f8 = 0;
    if (func_00149168(&state->f10) != 0) {
        return 1;
    }
    if (voice_create_pitch_history(&state->f14) != 0) {
        return 1;
    }
    if (func_00148D10(&state->f18) != 0) {
        return 1;
    }
    state->f20 = 1;
    state->f1C = 0;
    state->f28 = 1;
    state->f30 = 0;
    state->f34 = 100.0f;
    state->f38 = 0;
    state->f3C = 100.0f;
    state->f4C = 0;
    return 0;
}
